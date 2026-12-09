#!/usr/bin/env bash
# Linux only. User-invoked helper; never called by the catalog generator.
set -euo pipefail
if [[ $# -ne 5 ]]; then
  echo 'Usage: bash scripts/journal-network.sh BASE|B1_R0|...|N1|N2|N3|N4 server|client INTERFACE PEER_IPV4 REP' >&2
  exit 2
fi
profile=$1
role=$2
iface=$3
peer=$4
rep=$5
[[ $(uname -s) == Linux ]] || { echo 'Serve Linux con iproute2.' >&2; exit 2; }
[[ $role == server || $role == client ]] || exit 2
[[ $rep =~ ^[0-9]+$ ]] || exit 2
rep=$((10#$rep))
(( rep >= 1 && rep <= 10 )) || exit 2
python3 -c 'import ipaddress,sys; ipaddress.IPv4Address(sys.argv[1])' "$peer"
ip link show dev "$iface" >/dev/null
command -v tc >/dev/null

# Fixed queue budget, recorded in every profile. Pilot must check actual queue drops.
netem=(limit 10000)
case "$profile" in
  BASE|N0) ;;
  N1) netem+=(delay 10ms) ;;
  N2) netem+=(delay 10ms); [[ $role != client ]] || netem+=(loss random 0.1%); ;;
  N3) netem+=(delay 10ms); [[ $role != client ]] || netem+=(loss random 1%); ;;
  N4)
    netem+=(delay 10ms)
    # GE stationary loss approx 1%; mean bad-state run approx 10 packets.
    [[ $role != client ]] || netem+=(loss gemodel 0.1010101% 10% 100% 0%)
    ;;
  B*_R*)
    if [[ $profile =~ ^B(1|10|100)_R(0|10|50)$ ]]; then
      bandwidth=${BASH_REMATCH[1]}
      rtt=${BASH_REMATCH[2]}
      netem+=(delay "$(( rtt / 2 ))ms" rate "${bandwidth}mbit")
    else
      echo 'Profilo non riconosciuto.' >&2; exit 2
    fi
    ;;
  *) echo 'Profilo non riconosciuto.' >&2; exit 2 ;;
esac

# Refuse to replace somebody else's non-default root qdisc.
qdisc_json=$(tc -j qdisc show dev "$iface")
root_handle=$(python3 -c '
import json,sys
roots=[x for x in json.load(sys.stdin) if x.get("root")]
if len(roots)>1: raise SystemExit("Più root qdisc: verificare manualmente")
print(roots[0].get("handle","0:") if roots else "0:")
' <<< "$qdisc_json")
if [[ $profile == BASE || $profile == N0 ]]; then
  if [[ $root_handle == 7b00: ]]; then
    sudo tc qdisc del dev "$iface" root handle 7b00:
  elif [[ $root_handle != 0: ]]; then
    echo "Root esistente $root_handle: baseline lasciata invariata, verificarla." >&2
  fi
  tc -s qdisc show dev "$iface"
  exit 0
fi
if [[ $root_handle != 0: && $root_handle != 7b00: ]]; then
  echo "Root esistente $root_handle: nessuna sostituzione. Usare un'interfaccia di test dedicata." >&2
  exit 2
fi
if [[ $root_handle != 7b00: ]]; then
  sudo tc qdisc add dev "$iface" root handle 7b00: prio bands 3 \
    priomap 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  # Match only benchmark IPv4 traffic to the peer. SSH, NTP and ICMP stay unshaped.
  direction=dport
  [[ $role != server ]] || direction=sport
  for protocol in 6 17; do
    for port in 7001 1883; do
      sudo tc filter add dev "$iface" parent 7b00: protocol ip prio 1 u32 \
        match ip dst "$peer/32" match ip protocol "$protocol" 0xff \
        match ip "$direction" "$port" 0xffff flowid 7b00:3
    done
  done
fi
seed=$((20261209 + rep))
[[ $role != server ]] || seed=$((seed + 10000))
sudo tc qdisc replace dev "$iface" parent 7b00:3 handle 7b30: \
  netem "${netem[@]}" seed "$seed"
tc -s qdisc show dev "$iface"
tc filter show dev "$iface" parent 7b00:
