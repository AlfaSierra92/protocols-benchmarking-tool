#!/usr/bin/env python3
"""Generate commands and payloads, never start benchmarks or change the network."""
import argparse
import csv
import json
import math
from pathlib import Path
import random
import shlex

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "experiments/journal"
STACKS = ("tcp", "udp", "zmq", "mqtt0", "mqtt1", "mqtt2")


def matrix():
    rows = []

    def add(test_id, group, stack, workload="w1", serializer="protobuf",
            compression="none", rate=30, profile="BASE", duration=60,
            nodelay=1, topology="fiber", note=""):
        rows.append(dict(id=test_id, group=group, stack=stack, workload=workload,
                         serializer=serializer, compression=compression,
                         rate=rate, profile=profile, duration=duration,
                         nodelay=nodelay, topology=topology, note=note))

    # Historical workloads are reconstructed, never asserted byte-identical.
    for tag, stack in (("B1", "tcp"), ("B2", "udp"), ("B3", "zmq")):
        add("E0_" + tag, "E0", stack, "random512", "none", rate=1000, duration=30)
    for tag, stack, ser in (("S1", "tcp", "cbor"), ("S2", "tcp", "protobuf"),
                            ("S3", "zmq", "protobuf")):
        add("E0_" + tag, "E0", stack, "w10", ser, duration=30)
    for tag, stack in (("C1", "tcp"), ("C2", "zmq")):
        add("E0_" + tag, "E0", stack, "w50", compression="zstd", duration=30)
    for i, stack in enumerate(STACKS, 1):
        add(f"E0_P{i}", "E0", stack, "w50", duration=30,
            note="P6 aggiunge MQTT QoS 2 al confronto originale" if i == 6 else "")
    for tag, stack, rate in (("ST1", "tcp", 5000), ("ST2", "udp", 5000),
                              ("ST3", "tcp", 0), ("R1", "udp", 8000)):
        add("E0_" + tag, "E0", stack, "random512", "none", rate=rate, duration=30)
    add("E0_R2", "E0", "mqtt2", "w1", rate=200, duration=30)
    for stack in STACKS[:3]:
        for ser in ("none", "cbor", "protobuf"):
            for w in ("w1", "w10", "w50"):
                add(f"E1_{stack}_{ser}_{w}", "E1", stack, w, ser)
    for stack in STACKS[:2]:
        for comp in ("none", "zstd", "dict"):
            for w in ("w10", "w50"):
                for bandwidth in (1, 10, 100):
                    for rtt in (0, 10, 50):
                        profile = f"B{bandwidth}_R{rtt}"
                        add(f"E2_{stack}_{comp}_{w}_{profile}", "E2", stack, w,
                            compression=comp, profile=profile)
    for stack in STACKS:
        for w in ("w1", "w50"):
            for rate in (30, 200, 1000, 5000, 8000):
                add(f"E3_{stack}_{w}_{rate}hz", "E3", stack, w, rate=rate)
            for profile in ("N0", "N1", "N2", "N3", "N4"):
                add(f"E4_{stack}_{w}_{profile}", "E4", stack, w, profile=profile)
    # Fixed before any wireless measurements: latency, middleware, reliability, compression.
    for tag, stack, comp in (("udp", "udp", "none"), ("zmq", "zmq", "none"),
                              ("mqtt1", "mqtt1", "none"), ("tcp_zstd", "tcp", "zstd")):
        for w in ("w1", "w50"):
            add(f"E5_{tag}_{w}", "E5", stack, w, compression=comp, topology="wireless")
    for qos in range(3):
        for rate in (30, 1000):
            for nd in (0, 1):
                add(f"A1_mqtt{qos}_{rate}hz_nd{nd}", "A1", f"mqtt{qos}",
                    "w50", rate=rate, nodelay=nd)
    assert len({r["id"] for r in rows}) == len(rows) == 294
    return rows


def quoted(token):
    # These four variables are intentionally expanded by the user's shell.
    if token in ("$SERVER_IP", "$NTP_IP"):
        return '"' + token + '"'
    return shlex.quote(str(token))


def command(row, role, rep="${REP}", campaign="${CAMPAIGN}"):
    run_id = f"{campaign}_{row['id']}_r{rep}"
    protocol = "mqtt_tcp" if row["stack"].startswith("mqtt") else (
        "zmq_tcp" if row["stack"] == "zmq" else row["stack"])
    argv = ["./build/app/pb-tool", "--mode", "receiver" if role == "server" else "sender",
            "--protocol", protocol, "--host", "$SERVER_IP", "--port",
            "1883" if protocol == "mqtt_tcp" else "7001",
            "--serializer", row["serializer"], "--compression",
            "zstd" if row["compression"] == "dict" else row["compression"]]
    if row["workload"] == "random512":
        argv += ["--payload-format", "random", "--payload-size", "512"]
    else:
        argv += ["--payload-format", "json", "--payload-file",
                 f"payloads/journal/{row['workload']}.json"]
    if row["compression"] == "dict":
        argv += ["--zstd-dict", "payloads/journal/telemetry-wrapper-v1.zdict"]
    if protocol == "zmq_tcp":
        argv += ["--zmq-pattern", "push_pull"]
    if protocol == "mqtt_tcp":
        argv += ["--mqtt-qos", row["stack"][-1], "--mqtt-tcp-nodelay", str(row["nodelay"])]
    argv += ["--rate", str(row["rate"]), "--duration", str(row["duration"]),
             "--warmup", "5", "--receiver-timeout-extra", "30",
             "--ntp-server", "$NTP_IP"]
    # Expansion only in generated shell values, not in command execution here.
    chunks = [quoted(x) for x in argv]
    chunks += ["--run-id", f'"{run_id}"']
    if protocol == "mqtt_tcp":
        chunks += ["--mqtt-topic", f'"pbt/journal/{run_id}"']
    chunks += ["--meta", quoted("group=" + row["group"]), "--meta",
               quoted("network_profile=" + row["profile"]), "--meta",
               quoted("topology=" + row["topology"]), "--meta",
               "payload_schema=wrapper-v1", "--meta", "phase=pilot"]
    if role == "client":
        chunks += ["--log-sender"]
    continuation = " " + chr(92) + "\n  "
    return (f'env PBT_OUTPUT_DIR="./results/journal/{campaign}/{role}"' + continuation
            + continuation.join(" ".join(chunks[i:i + 8]) for i in range(0, len(chunks), 8)))


def network_command(row, role):
    iface = "$SERVER_IFACE" if role == "server" else "$CLIENT_IFACE"
    peer = "$CLIENT_IP" if role == "server" else "$SERVER_IP"
    profile = "BASE" if row["profile"] == "N0" else row["profile"]
    if row["topology"] == "wireless":
        return '# Seleziona interfaccia e IP wireless; nessuna emulazione.\n' + (
            f'bash scripts/journal-network.sh BASE {role} "{iface}" "{peer}" "$REP"')
    return f'bash scripts/journal-network.sh {profile} {role} "{iface}" "{peer}" "$REP"'


def write_catalog(rows):
    OUT.mkdir(parents=True, exist_ok=True)
    for nd in (0, 1):
        (OUT / f"mosquitto-nd{nd}.conf").write_text(
            "listener 1883 0.0.0.0\nallow_anonymous true\npersistence false\n"
            f"set_tcp_nodelay {'true' if nd else 'false'}\n"
            "log_type error\nlog_type warning\n")
    with (OUT / "test-matrix.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=rows[0].keys())
        w.writeheader()
        w.writerows(rows)
    text = ["# Catalogo completo dei comandi server/client", "",
            "Generato da scripts/journal_commands.py. 294 condizioni: 263 principali, "
            "19 ricostruzioni E0 e 12 ablation MQTT A1. I comandi sono preparatori/pilot "
            "per il codice attuale wrapper-v1, non certificano la validità della campagna journal.", "",
            "Leggere prima docs/journal-test-commands.md. Eseguire dal root del repository su "
            "entrambi gli host. Esportare SERVER_IP, CLIENT_IP, NTP_IP, SERVER_IFACE, "
            "CLIENT_IFACE, CAMPAIGN e REP. Avviare un solo test alla volta, prima server "
            "e poi client quando compare [READY]. Il broker gira sul server in un altro terminale.", "",
            "Ogni blocco di rete va eseguito PRIMA del relativo processo, su Linux. "
            "BASE elimina solo la qdisc con handle riservato da noi; non tocca altre qdisc. "
            "Non cambiare profilo durante una run.", ""]
    for group in ("E0", "E1", "E2", "E3", "E4", "E5", "A1"):
        subset = [r for r in rows if r["group"] == group]
        text += [f"## {group} — {len(subset)} condizioni", ""]
        for row in subset:
            text += [f"### {row['id']}", "",
                     f"Stack: {row['stack']}; payload: {row['workload']}; serializer: "
                     f"{row['serializer']}; compressione: {row['compression']}; frequenza: "
                     f"{row['rate']} Hz (0 = burst); misura: {row['duration']} s; "
                     f"profilo: {row['profile']}; topologia: {row['topology']}.", ""]
            if row["note"]:
                text += [row["note"], ""]
            for role in ("server", "client"):
                text += [f"**{role.capitalize()} — rete e processo**", "", "```bash",
                         network_command(row, role) + " && " + chr(92),
                         command(row, role), "```", ""]
    (OUT / "all-test-commands.md").write_text("\n".join(text))


def varint(value):
    result = bytearray()
    while value > 127:
        result.append((value & 127) | 128)
        value >>= 7
    return bytes(result + bytes([value]))


def batch(n, sample, rng):
    return {"records": [dict(vehicle_id=f"VEH-{i:03d}",
              timestamp_ms=1700000000000 + sample * 100,
              lat=round(44.6471 + i * .00001 + sample * .000001, 7),
              lon=round(10.9252 + i * .00001, 7),
              speed_kmh=round(45 + math.sin(sample / 10 + i) * 4, 2),
              heading_deg=round((92 + i + sample * .1) % 360, 1),
              altitude_m=42.1, satellites=8 + i % 4,
              rssi_dbm=rng.randint(-85, -55)) for i in range(n)]}


def prepare_payloads():
    destination = ROOT / "payloads/journal"
    destination.mkdir(parents=True, exist_ok=True)
    # Top-level array = message sequence; each object contains a complete batch.
    for n in (1, 10, 50):
        rng = random.Random(20261209 + n)
        data = [batch(n, k, rng) for k in range(120)]
        (destination / f"w{n}.json").write_text(json.dumps(data, separators=(",", ":")) + "\n")
    training = destination / "training-wrapper-v1"
    training.mkdir(exist_ok=True)
    rng = random.Random(20270001)
    for k in range(240):
        data = json.dumps(batch((1, 10, 50)[k % 3], 10000 + k, rng),
                          separators=(",", ":")).encode()
        # Exact wire representation of the current PbtPayload schema, not a future schema.
        wire = b"\x0a" + varint(len(data)) + data + b"\x12\x04json"
        (training / f"sample-{k:04d}.bin").write_bytes(wire)
    print("Creati w1/w10/w50 e 240 campioni separati per il dizionario wrapper-v1.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--prepare-payloads", action="store_true")
    parser.add_argument("--show", metavar="TEST_ID")
    parser.add_argument("--rep", type=int, default=1)
    args = parser.parse_args()
    rows = matrix()
    if not 1 <= args.rep <= 10:
        parser.error("--rep deve essere compreso fra 1 e 10")
    if args.prepare_payloads:
        prepare_payloads()
    if args.show:
        match = next((r for r in rows if r["id"] == args.show), None)
        if match is None:
            parser.error("TEST_ID inesistente; consultare test-matrix.csv")
        for role in ("server", "client"):
            print(f"# {role}\n{network_command(match, role)} && " + chr(92)
                  + f"\n{command(match, role, str(args.rep))}\n")
    else:
        write_catalog(rows)
        print("Creati experiments/journal/test-matrix.csv e all-test-commands.md (294 condizioni).")


if __name__ == "__main__":
    main()
