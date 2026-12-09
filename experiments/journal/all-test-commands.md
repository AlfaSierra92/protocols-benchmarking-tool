# Catalogo completo dei comandi server/client

Generato da scripts/journal_commands.py. 294 condizioni: 263 principali, 19 ricostruzioni E0 e 12 ablation MQTT A1. I comandi sono preparatori/pilot per il codice attuale wrapper-v1, non certificano la validità della campagna journal.

Leggere prima docs/journal-test-commands.md. Eseguire dal root del repository su entrambi gli host. Esportare SERVER_IP, CLIENT_IP, NTP_IP, SERVER_IFACE, CLIENT_IFACE, CAMPAIGN e REP. Avviare un solo test alla volta, prima server e poi client quando compare [READY]. Il broker gira sul server in un altro terminale.

Ogni blocco di rete va eseguito PRIMA del relativo processo, su Linux. BASE elimina solo la qdisc con handle riservato da noi; non tocca altre qdisc. Non cambiare profilo durante una run.

## E0 — 19 condizioni

### E0_B1

Stack: tcp; payload: random512; serializer: none; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 1000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_B1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 1000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_B1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_B2

Stack: udp; payload: random512; serializer: none; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 1000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_B2_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 1000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_B2_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_B3

Stack: zmq; payload: random512; serializer: none; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --zmq-pattern push_pull --rate 1000 --duration 30 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_B3_r${REP}" --meta \
  group=E0 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --zmq-pattern push_pull --rate 1000 --duration 30 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_B3_r${REP}" --meta \
  group=E0 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E0_S1

Stack: tcp; payload: w10; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_S1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_S1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_S2

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_S2_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_S2_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_S3

Stack: zmq; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --zmq-pattern push_pull --rate 30 --duration 30 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_S3_r${REP}" --meta \
  group=E0 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --zmq-pattern push_pull --rate 30 --duration 30 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_S3_r${REP}" --meta \
  group=E0 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E0_C1

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_C1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_C1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_C2

Stack: zmq; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 30 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_C2_r${REP}" --meta \
  group=E0 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 30 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_C2_r${REP}" --meta \
  group=E0 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E0_P1

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_P1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_P1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_P2

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_P2_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_P2_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_P3

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 30 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_P3_r${REP}" --meta \
  group=E0 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 30 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_P3_r${REP}" --meta \
  group=E0 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E0_P4

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  30 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E0_P4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E0_P4_r${REP}" --meta group=E0 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  30 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E0_P4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E0_P4_r${REP}" --meta group=E0 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_P5

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  30 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E0_P5_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E0_P5_r${REP}" --meta group=E0 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  30 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E0_P5_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E0_P5_r${REP}" --meta group=E0 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_P6

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

P6 aggiunge MQTT QoS 2 al confronto originale

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  30 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E0_P6_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E0_P6_r${REP}" --meta group=E0 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  30 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E0_P6_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E0_P6_r${REP}" --meta group=E0 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_ST1

Stack: tcp; payload: random512; serializer: none; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 5000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_ST1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 5000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_ST1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_ST2

Stack: udp; payload: random512; serializer: none; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 5000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_ST2_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 5000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_ST2_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_ST3

Stack: tcp; payload: random512; serializer: none; compressione: none; frequenza: 0 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 0 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_ST3_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 0 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_ST3_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_R1

Stack: udp; payload: random512; serializer: none; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 8000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_R1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format random --payload-size \
  512 --rate 8000 --duration 30 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E0_R1_r${REP}" --meta group=E0 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E0_R2

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 30 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  30 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E0_R2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E0_R2_r${REP}" --meta group=E0 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  30 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E0_R2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E0_R2_r${REP}" --meta group=E0 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

## E1 — 27 condizioni

### E1_tcp_none_w1

Stack: tcp; payload: w1; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_none_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_none_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_tcp_none_w10

Stack: tcp; payload: w10; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_none_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_none_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_tcp_none_w50

Stack: tcp; payload: w50; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_none_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_none_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_tcp_cbor_w1

Stack: tcp; payload: w1; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_cbor_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_cbor_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_tcp_cbor_w10

Stack: tcp; payload: w10; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_cbor_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_cbor_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_tcp_cbor_w50

Stack: tcp; payload: w50; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_cbor_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_cbor_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_tcp_protobuf_w1

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_protobuf_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_protobuf_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_tcp_protobuf_w10

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_protobuf_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_protobuf_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_tcp_protobuf_w50

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_protobuf_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_tcp_protobuf_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_none_w1

Stack: udp; payload: w1; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_none_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_none_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_none_w10

Stack: udp; payload: w10; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_none_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_none_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_none_w50

Stack: udp; payload: w50; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_none_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_none_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_cbor_w1

Stack: udp; payload: w1; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_cbor_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_cbor_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_cbor_w10

Stack: udp; payload: w10; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_cbor_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_cbor_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_cbor_w50

Stack: udp; payload: w50; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_cbor_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_cbor_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_protobuf_w1

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_protobuf_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_protobuf_w1_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_protobuf_w10

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_protobuf_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_protobuf_w10_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_udp_protobuf_w50

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_protobuf_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_udp_protobuf_w50_r${REP}" --meta group=E1 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E1_zmq_none_w1

Stack: zmq; payload: w1; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_none_w1_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_none_w1_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E1_zmq_none_w10

Stack: zmq; payload: w10; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_none_w10_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_none_w10_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E1_zmq_none_w50

Stack: zmq; payload: w50; serializer: none; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_none_w50_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer none --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_none_w50_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E1_zmq_cbor_w1

Stack: zmq; payload: w1; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_cbor_w1_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_cbor_w1_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E1_zmq_cbor_w10

Stack: zmq; payload: w10; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_cbor_w10_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_cbor_w10_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E1_zmq_cbor_w50

Stack: zmq; payload: w50; serializer: cbor; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_cbor_w50_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer cbor --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_cbor_w50_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E1_zmq_protobuf_w1

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_protobuf_w1_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_protobuf_w1_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E1_zmq_protobuf_w10

Stack: zmq; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_protobuf_w10_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_protobuf_w10_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E1_zmq_protobuf_w50

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_protobuf_w50_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E1_zmq_protobuf_w50_r${REP}" --meta \
  group=E1 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

## E2 — 108 condizioni

### E2_tcp_none_w10_B1_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w10_B1_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w10_B1_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w10_B10_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w10_B10_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w10_B10_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w10_B100_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w10_B100_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w10_B100_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w10_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B1_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B1_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B1_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B10_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B10_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B10_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B100_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B100_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_none_w50_B100_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_none_w50_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B1_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B1_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B1_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B10_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B10_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B10_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B100_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B100_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w10_B100_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w10_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B1_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B1_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B1_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B10_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B10_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B10_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B100_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B100_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_zstd_w50_B100_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_zstd_w50_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_tcp_dict_w10_B1_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B1_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B1_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w10_B1_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B1_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B1_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w10_B1_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B1_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B1_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w10_B10_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B10_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B10_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w10_B10_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B10_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B10_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w10_B10_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B10_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B10_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w10_B100_R0

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B100_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B100_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w10_B100_R10

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B100_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B100_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w10_B100_R50

Stack: tcp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B100_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w10_B100_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B1_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B1_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B1_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B1_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B1_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B1_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B1_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B1_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B1_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B10_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B10_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B10_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B10_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B10_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B10_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B10_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B10_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B10_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B100_R0

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B100_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B100_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B100_R10

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B100_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B100_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_tcp_dict_w50_B100_R50

Stack: tcp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B100_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_tcp_dict_w50_B100_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_none_w10_B1_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w10_B1_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w10_B1_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w10_B10_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w10_B10_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w10_B10_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w10_B100_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w10_B100_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w10_B100_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w10_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B1_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B1_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B1_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B10_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B10_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B10_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B100_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B100_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_none_w50_B100_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_none_w50_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B1_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B1_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B1_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B10_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B10_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B10_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B100_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B100_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w10_B100_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w10_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B1_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B1_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B1_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B1_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B1_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B1_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B10_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B10_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B10_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B10_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B10_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B10_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B100_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B100_R0_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B100_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B100_R10_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_zstd_w50_B100_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_zstd_w50_B100_R50_r${REP}" --meta group=E2 --meta \
  network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E2_udp_dict_w10_B1_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B1_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B1_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w10_B1_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B1_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B1_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w10_B1_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B1_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B1_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w10_B10_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B10_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B10_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w10_B10_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B10_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B10_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w10_B10_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B10_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B10_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w10_B100_R0

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B100_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B100_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w10_B100_R10

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B100_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B100_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w10_B100_R50

Stack: udp; payload: w10; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B100_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w10.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w10_B100_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B1_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B1_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B1_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B1_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B1_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B1_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B1_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B1_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B1_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B1_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B1_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B1_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B10_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B10_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B10_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B10_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B10_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B10_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B10_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B10_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B10_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B10_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B10_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B10_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B100_R0

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B100_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R0 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B100_R0_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B100_R10

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R10; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B100_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R10 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B100_R10_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R10 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E2_udp_dict_w50_B100_R50

Stack: udp; payload: w50; serializer: protobuf; compressione: dict; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: B100_R50; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B100_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh B100_R50 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --zstd-dict payloads/journal/telemetry-wrapper-v1.zdict --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E2_udp_dict_w50_B100_R50_r${REP}" --meta \
  group=E2 --meta network_profile=B100_R50 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

## E3 — 60 condizioni

### E3_tcp_w1_30hz

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_30hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_30hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w1_200hz

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 200 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_200hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 200 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_200hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w1_1000hz

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 1000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_1000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 1000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_1000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w1_5000hz

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 5000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_5000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 5000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_5000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w1_8000hz

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 8000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_8000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 8000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w1_8000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w50_30hz

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_30hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_30hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w50_200hz

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 200 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_200hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 200 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_200hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w50_1000hz

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 1000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_1000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 1000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_1000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w50_5000hz

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 5000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_5000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 5000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_5000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_tcp_w50_8000hz

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 8000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_8000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 8000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_tcp_w50_8000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w1_30hz

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_30hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_30hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w1_200hz

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 200 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_200hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 200 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_200hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w1_1000hz

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 1000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_1000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 1000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_1000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w1_5000hz

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 5000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_5000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 5000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_5000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w1_8000hz

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 8000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_8000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 8000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w1_8000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w50_30hz

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_30hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_30hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w50_200hz

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 200 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_200hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 200 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_200hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w50_1000hz

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 1000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_1000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 1000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_1000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w50_5000hz

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 5000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_5000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 5000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_5000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_udp_w50_8000hz

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 8000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_8000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 8000 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_udp_w50_8000hz_r${REP}" --meta group=E3 --meta \
  network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_zmq_w1_30hz

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_30hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_30hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w1_200hz

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 200 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_200hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 200 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_200hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w1_1000hz

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 1000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_1000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 1000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_1000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w1_5000hz

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 5000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_5000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 5000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_5000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w1_8000hz

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 8000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_8000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 8000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w1_8000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w50_30hz

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_30hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_30hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w50_200hz

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 200 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_200hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 200 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_200hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w50_1000hz

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 1000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_1000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 1000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_1000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w50_5000hz

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 5000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_5000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 5000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_5000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_zmq_w50_8000hz

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 8000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_8000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 8000 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E3_zmq_w50_8000hz_r${REP}" --meta \
  group=E3 --meta network_profile=BASE --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E3_mqtt0_w1_30hz

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w1_200hz

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w1_1000hz

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w1_5000hz

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w1_8000hz

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w1_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w1_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w50_30hz

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w50_200hz

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w50_1000hz

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w50_5000hz

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt0_w50_8000hz

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt0_w50_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt0_w50_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w1_30hz

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w1_200hz

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w1_1000hz

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w1_5000hz

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w1_8000hz

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w1_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w1_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w50_30hz

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w50_200hz

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w50_1000hz

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w50_5000hz

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt1_w50_8000hz

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt1_w50_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt1_w50_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w1_30hz

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w1_200hz

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w1_1000hz

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w1_5000hz

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w1_8000hz

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w1_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w1_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w50_30hz

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_30hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_30hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w50_200hz

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 200 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 200 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_200hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_200hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w50_1000hz

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_1000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_1000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w50_5000hz

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 5000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 5000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_5000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_5000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E3_mqtt2_w50_8000hz

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 8000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 8000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E3_mqtt2_w50_8000hz_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E3_mqtt2_w50_8000hz_r${REP}" --meta group=E3 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

## E4 — 60 condizioni

### E4_tcp_w1_N0

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N0_r${REP}" --meta group=E4 --meta \
  network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N0_r${REP}" --meta group=E4 --meta \
  network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w1_N1

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N1_r${REP}" --meta group=E4 --meta \
  network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N1_r${REP}" --meta group=E4 --meta \
  network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w1_N2

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N2_r${REP}" --meta group=E4 --meta \
  network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N2_r${REP}" --meta group=E4 --meta \
  network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w1_N3

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N3_r${REP}" --meta group=E4 --meta \
  network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N3_r${REP}" --meta group=E4 --meta \
  network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w1_N4

Stack: tcp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N4_r${REP}" --meta group=E4 --meta \
  network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w1_N4_r${REP}" --meta group=E4 --meta \
  network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w50_N0

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N0_r${REP}" --meta group=E4 --meta \
  network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N0_r${REP}" --meta group=E4 --meta \
  network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w50_N1

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N1_r${REP}" --meta group=E4 --meta \
  network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N1_r${REP}" --meta group=E4 --meta \
  network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w50_N2

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N2_r${REP}" --meta group=E4 --meta \
  network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N2_r${REP}" --meta group=E4 --meta \
  network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w50_N3

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N3_r${REP}" --meta group=E4 --meta \
  network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N3_r${REP}" --meta group=E4 --meta \
  network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_tcp_w50_N4

Stack: tcp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N4_r${REP}" --meta group=E4 --meta \
  network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_tcp_w50_N4_r${REP}" --meta group=E4 --meta \
  network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w1_N0

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N0_r${REP}" --meta group=E4 --meta \
  network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N0_r${REP}" --meta group=E4 --meta \
  network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w1_N1

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N1_r${REP}" --meta group=E4 --meta \
  network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N1_r${REP}" --meta group=E4 --meta \
  network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w1_N2

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N2_r${REP}" --meta group=E4 --meta \
  network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N2_r${REP}" --meta group=E4 --meta \
  network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w1_N3

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N3_r${REP}" --meta group=E4 --meta \
  network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N3_r${REP}" --meta group=E4 --meta \
  network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w1_N4

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N4_r${REP}" --meta group=E4 --meta \
  network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w1_N4_r${REP}" --meta group=E4 --meta \
  network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w50_N0

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N0_r${REP}" --meta group=E4 --meta \
  network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N0_r${REP}" --meta group=E4 --meta \
  network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w50_N1

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N1_r${REP}" --meta group=E4 --meta \
  network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N1_r${REP}" --meta group=E4 --meta \
  network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w50_N2

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N2_r${REP}" --meta group=E4 --meta \
  network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N2_r${REP}" --meta group=E4 --meta \
  network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w50_N3

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N3_r${REP}" --meta group=E4 --meta \
  network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N3_r${REP}" --meta group=E4 --meta \
  network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_udp_w50_N4

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N4_r${REP}" --meta group=E4 --meta \
  network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_udp_w50_N4_r${REP}" --meta group=E4 --meta \
  network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_zmq_w1_N0

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N0_r${REP}" --meta \
  group=E4 --meta network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N0_r${REP}" --meta \
  group=E4 --meta network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w1_N1

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N1_r${REP}" --meta \
  group=E4 --meta network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N1_r${REP}" --meta \
  group=E4 --meta network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w1_N2

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N2_r${REP}" --meta \
  group=E4 --meta network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N2_r${REP}" --meta \
  group=E4 --meta network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w1_N3

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N3_r${REP}" --meta \
  group=E4 --meta network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N3_r${REP}" --meta \
  group=E4 --meta network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w1_N4

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N4_r${REP}" --meta \
  group=E4 --meta network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w1_N4_r${REP}" --meta \
  group=E4 --meta network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w50_N0

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N0_r${REP}" --meta \
  group=E4 --meta network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N0_r${REP}" --meta \
  group=E4 --meta network_profile=N0 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w50_N1

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N1_r${REP}" --meta \
  group=E4 --meta network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N1_r${REP}" --meta \
  group=E4 --meta network_profile=N1 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w50_N2

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N2_r${REP}" --meta \
  group=E4 --meta network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N2_r${REP}" --meta \
  group=E4 --meta network_profile=N2 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w50_N3

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N3_r${REP}" --meta \
  group=E4 --meta network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N3_r${REP}" --meta \
  group=E4 --meta network_profile=N3 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_zmq_w50_N4

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N4_r${REP}" --meta \
  group=E4 --meta network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E4_zmq_w50_N4_r${REP}" --meta \
  group=E4 --meta network_profile=N4 --meta topology=fiber --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E4_mqtt0_w1_N0

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w1_N1

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w1_N2

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w1_N3

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w1_N4

Stack: mqtt0; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w1_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w1_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w50_N0

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w50_N1

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w50_N2

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w50_N3

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt0_w50_N4

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt0_w50_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt0_w50_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w1_N0

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w1_N1

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w1_N2

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w1_N3

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w1_N4

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w1_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w1_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w50_N0

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w50_N1

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w50_N2

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w50_N3

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt1_w50_N4

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt1_w50_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt1_w50_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w1_N0

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w1_N1

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w1_N2

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w1_N3

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w1_N4

Stack: mqtt2; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w1_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w1_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w50_N0

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N0; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N0_r${REP}" --meta group=E4 --meta network_profile=N0 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w50_N1

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N1; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N1 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N1 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N1_r${REP}" --meta group=E4 --meta network_profile=N1 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w50_N2

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N2; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N2 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N2 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N2_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N2_r${REP}" --meta group=E4 --meta network_profile=N2 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w50_N3

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N3; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N3 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N3 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N3_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N3_r${REP}" --meta group=E4 --meta network_profile=N3 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E4_mqtt2_w50_N4

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: N4; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh N4 server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh N4 client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E4_mqtt2_w50_N4_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E4_mqtt2_w50_N4_r${REP}" --meta group=E4 --meta network_profile=N4 --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

## E5 — 8 condizioni

### E5_udp_w1

Stack: udp; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: wireless.

**Server — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_udp_w1_r${REP}" --meta group=E5 --meta \
  network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_udp_w1_r${REP}" --meta group=E5 --meta \
  network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E5_udp_w50

Stack: udp; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: wireless.

**Server — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_udp_w50_r${REP}" --meta group=E5 --meta \
  network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol udp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_udp_w50_r${REP}" --meta group=E5 --meta \
  network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E5_zmq_w1

Stack: zmq; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: wireless.

**Server — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_zmq_w1_r${REP}" --meta \
  group=E5 --meta network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_zmq_w1_r${REP}" --meta \
  group=E5 --meta network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E5_zmq_w50

Stack: zmq; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: wireless.

**Server — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_zmq_w50_r${REP}" --meta \
  group=E5 --meta network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta \
  phase=pilot
```

**Client — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol zmq_tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --zmq-pattern push_pull --rate 30 --duration 60 --warmup \
  5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_zmq_w50_r${REP}" --meta \
  group=E5 --meta network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta \
  phase=pilot --log-sender
```

### E5_mqtt1_w1

Stack: mqtt1; payload: w1; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: wireless.

**Server — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E5_mqtt1_w1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E5_mqtt1_w1_r${REP}" --meta group=E5 --meta network_profile=BASE --meta \
  topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w1.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E5_mqtt1_w1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E5_mqtt1_w1_r${REP}" --meta group=E5 --meta network_profile=BASE --meta \
  topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E5_mqtt1_w50

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: wireless.

**Server — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E5_mqtt1_w50_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E5_mqtt1_w50_r${REP}" --meta group=E5 --meta network_profile=BASE --meta \
  topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_E5_mqtt1_w50_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_E5_mqtt1_w50_r${REP}" --meta group=E5 --meta network_profile=BASE --meta \
  topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E5_tcp_zstd_w1

Stack: tcp; payload: w1; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: wireless.

**Server — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_tcp_zstd_w1_r${REP}" --meta group=E5 --meta \
  network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w1.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_tcp_zstd_w1_r${REP}" --meta group=E5 --meta \
  network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### E5_tcp_zstd_w50

Stack: tcp; payload: w50; serializer: protobuf; compressione: zstd; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: wireless.

**Server — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_tcp_zstd_w50_r${REP}" --meta group=E5 --meta \
  network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
# Seleziona interfaccia e IP wireless; nessuna emulazione.
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol tcp --host "$SERVER_IP" --port \
  7001 --serializer protobuf --compression zstd --payload-format json --payload-file \
  payloads/journal/w50.json --rate 30 --duration 60 --warmup 5 --receiver-timeout-extra \
  30 --ntp-server "$NTP_IP" --run-id "${CAMPAIGN}_E5_tcp_zstd_w50_r${REP}" --meta group=E5 --meta \
  network_profile=BASE --meta topology=wireless --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

## A1 — 12 condizioni

### A1_mqtt0_30hz_nd0

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 0 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt0_30hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt0_30hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 0 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt0_30hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt0_30hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt0_30hz_nd1

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt0_30hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt0_30hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt0_30hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt0_30hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt0_1000hz_nd0

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 0 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt0_1000hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt0_1000hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 0 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt0_1000hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt0_1000hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt0_1000hz_nd1

Stack: mqtt0; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt0_1000hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt0_1000hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 0 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt0_1000hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt0_1000hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt1_30hz_nd0

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 0 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt1_30hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt1_30hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 0 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt1_30hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt1_30hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt1_30hz_nd1

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt1_30hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt1_30hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt1_30hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt1_30hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt1_1000hz_nd0

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 0 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt1_1000hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt1_1000hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 0 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt1_1000hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt1_1000hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt1_1000hz_nd1

Stack: mqtt1; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt1_1000hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt1_1000hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 1 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt1_1000hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt1_1000hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt2_30hz_nd0

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 0 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt2_30hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt2_30hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 0 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt2_30hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt2_30hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt2_30hz_nd1

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 30 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt2_30hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt2_30hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 30 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt2_30hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt2_30hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt2_1000hz_nd0

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 0 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt2_1000hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt2_1000hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 0 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt2_1000hz_nd0_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt2_1000hz_nd0_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```

### A1_mqtt2_1000hz_nd1

Stack: mqtt2; payload: w50; serializer: protobuf; compressione: none; frequenza: 1000 Hz (0 = burst); misura: 60 s; profilo: BASE; topologia: fiber.

**Server — rete e processo**

```bash
bash scripts/journal-network.sh BASE server "$SERVER_IFACE" "$CLIENT_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/server" \
  ./build/app/pb-tool --mode receiver --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt2_1000hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt2_1000hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot
```

**Client — rete e processo**

```bash
bash scripts/journal-network.sh BASE client "$CLIENT_IFACE" "$SERVER_IP" "$REP" && \
env PBT_OUTPUT_DIR="./results/journal/${CAMPAIGN}/client" \
  ./build/app/pb-tool --mode sender --protocol mqtt_tcp --host "$SERVER_IP" --port \
  1883 --serializer protobuf --compression none --payload-format json --payload-file \
  payloads/journal/w50.json --mqtt-qos 2 --mqtt-tcp-nodelay 1 --rate 1000 --duration \
  60 --warmup 5 --receiver-timeout-extra 30 --ntp-server "$NTP_IP" --run-id \
  "${CAMPAIGN}_A1_mqtt2_1000hz_nd1_r${REP}" --mqtt-topic "pbt/journal/${CAMPAIGN}_A1_mqtt2_1000hz_nd1_r${REP}" --meta group=A1 --meta network_profile=BASE --meta \
  topology=fiber --meta payload_schema=wrapper-v1 --meta phase=pilot --log-sender
```
