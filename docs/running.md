# Running

All examples below run on a single machine (loopback). For cross-machine runs substitute the receiver's IP for `127.0.0.1` in `--host`. Always start the **Receiver first** and wait for the `[READY]` log line before launching the Sender.

---

## Example 1 — Raw TCP, no serialization, no compression

The simplest possible run. Sends 512-byte random-bytes messages at 500 msg/s over TCP for 10 seconds.

**Terminal 1 (Receiver):**
```bash
./build/app/pb-tool \
  --mode receiver \
  --protocol tcp \
  --port 5555 \
  --run-id test01
```

**Terminal 2 (Sender):**
```bash
./build/app/pb-tool \
  --mode sender \
  --protocol tcp \
  --host 127.0.0.1 --port 5555 \
  --payload-format random --payload-size 512 \
  --rate 500 --duration 10 \
  --run-id test01
```

Results written to `./results/test01_tcp_none_none/`.

---

## Example 2 — Raw UDP

Replace `--protocol tcp` with `--protocol udp`. Application-level fragmentation is handled automatically for payloads larger than MTU (default 1472 B).

```bash
# Receiver
./build/app/pb-tool --mode receiver --protocol udp --port 5556 --run-id test02

# Sender
./build/app/pb-tool --mode sender --protocol udp \
  --host 127.0.0.1 --port 5556 \
  --payload-format random --payload-size 2048 \
  --rate 200 --duration 10 --run-id test02
```

---

## Example 3 — ZeroMQ PUSH/PULL with Protobuf + Zstd

```bash
# Receiver (PULL binds)
./build/app/pb-tool \
  --mode receiver \
  --protocol zmq_tcp --zmq-pattern push_pull \
  --port 5557 \
  --run-id test03

# Sender (PUSH connects)
./build/app/pb-tool \
  --mode sender \
  --protocol zmq_tcp --zmq-pattern push_pull \
  --host 127.0.0.1 --port 5557 \
  --serializer protobuf --compression zstd \
  --payload-format random --payload-size 1024 \
  --rate 1000 --duration 10 \
  --run-id test03
```

---

## Example 4 — ZeroMQ PUB/SUB

> **Topology:** Publisher **binds**, Subscriber **connects**. Start the Sender (Publisher) first — messages published before the subscription is established are dropped.

```bash
# Sender/Publisher (start first — PUB binds)
./build/app/pb-tool \
  --mode sender \
  --protocol zmq_tcp --zmq-pattern pub_sub \
  --port 5558 \
  --payload-format random --payload-size 256 \
  --rate 100 --duration 10 \
  --run-id test04

# Receiver/Subscriber (SUB connects)
./build/app/pb-tool \
  --mode receiver \
  --protocol zmq_tcp --zmq-pattern pub_sub \
  --host 127.0.0.1 --port 5558 \
  --run-id test04
```

---

## Example 5 — MQTT QoS 1 with CBOR and a JSON payload file

Requires a running MQTT broker (e.g. `mosquitto -p 1883`).

```bash
# Receiver
./build/app/pb-tool \
  --mode receiver \
  --protocol mqtt_tcp \
  --host 127.0.0.1 --port 1883 \
  --mqtt-topic pbt/bench --mqtt-qos 1 \
  --run-id test05

# Sender
./build/app/pb-tool \
  --mode sender \
  --protocol mqtt_tcp \
  --host 127.0.0.1 --port 1883 \
  --mqtt-topic pbt/bench --mqtt-qos 1 \
  --serializer cbor --compression none \
  --payload-file payloads/sample_telemetry.json --payload-format json \
  --rate 50 --duration 10 \
  --run-id test05
```

### MQTT and Nagle

Small MQTT messages can wait for Nagle's algorithm on **both** TCP hops (sender → broker →
receiver): with paho and stock Mosquitto it is on for both, unlike the `tcp` transport and ZMQ,
which disable it. Measured on loopback with 1 ms delay / 2 % loss, 50 Hz, 4000 B, QoS 0: e2e
p50 47 ms with both on, ~3 ms with both off. To benchmark MQTT itself rather than Nagle:

- client side: `--mqtt-tcp-nodelay 1` (or `"mqtt_tcp_nodelay": true`) on sender **and** receiver
- broker side: `set_tcp_nodelay true` in `mosquitto.conf`

`mqtt_tcp_nodelay` is recorded in each run's `config.json`; the analyzer labels such runs
`MQTT QoS n nodelay`. paho has no API for socket options: the switch comes from
`cmake/patches/paho_tcp_nodelay.patch`, applied automatically at configure time.

---

## Example 6 — Using a Run Config file (recommended for repeated runs)

Config files in `configs/examples/` bundle all parameters. CLI flags override individual fields.

```bash
# Receiver
./build/app/pb-tool --mode receiver \
  --config configs/examples/tcp_protobuf_zstd.json \
  --run-id run001

# Sender (override host via CLI)
./build/app/pb-tool --mode sender \
  --config configs/examples/tcp_protobuf_zstd.json \
  --host 192.168.1.42 \
  --run-id run001
```

---

## Example 7 — Warmup + metadata labels

The warmup period excludes initial packets from statistics (absorbs JIT, buffer fill, connection setup). Use `--meta` to tag runs for later filtering.

```bash
./build/app/pb-tool --mode sender \
  --protocol tcp --host 127.0.0.1 --port 5555 \
  --rate 1000 --duration 30 --warmup 5 \
  --meta env=lab --meta distance_m=10 --meta obstacle=none \
  --run-id exp01
```

---

## Full CLI Reference

```
pb-tool [OPTIONS]

Required:
  --mode receiver|sender
  --run-id <id>            Short alphanumeric identifier for this run

Configuration:
  --config <file>          Load Run Config JSON (CLI flags override file fields)
  --protocol mqtt_tcp|zmq_tcp|tcp|udp
  --serializer none|cbor|protobuf
  --compression none|zstd
  --host <host>            Sender target host (Receiver ignores this, binds 0.0.0.0)
  --port <port>
  --payload-file <path>    File in payloads/; omit for random bytes
  --payload-format text|json|yaml|kv|binary|random

Timing:
  --rate <hz>              Target messages/second (0 = burst mode)
  --duration <s>           Measurement phase duration (default: 30)
  --warmup <s>             Warmup phase duration (default: 5)

Protocol-specific:
  --mqtt-topic <topic>
  --mqtt-qos 0|1|2
  --mqtt-tcp-nodelay 0|1   Disable Nagle on the MQTT client socket (default 0 = paho's own
                           behavior; see "MQTT and Nagle" below)
  --zmq-pattern push_pull|pub_sub
  --zmq-topic <prefix>     ZMQ PUB/SUB topic prefix (empty = subscribe-all)
  --zstd-dict <path>       Pre-trained Zstd dictionary file (both sides need it)

Receiver:
  --receiver-timeout-extra <s>   Extra seconds to wait for late packets (default: 5)
                                 Rule of thumb: 3× expected max one-way latency

Other:
  --no-ntp                 Skip NTP clock sync (use if machines share system NTP/PTP)
  --ntp-server <host>      NTP server to query (default: try 127.0.0.1 first, fall
                           back to pool.ntp.org; env PBT_NTP_SERVER)
  --ntp-skip-loopback      Sender only, opt-in: skip NTP when --host is loopback
                           (same clock as receiver — see NTP section below)
  --log-sender             Write sender_log.csv (Sender only)
  --meta key=value         Add metadata tag (repeatable)
```

---

## NTP Clock Synchronisation

The tool queries an SNTP server at startup and embeds the offset (plus an uncertainty bound) in
every `WireHeader`. End-to-end delay is corrected for clock differences between machines. A single
SNTP exchange has an error proportional to network path asymmetry (hundreds of µs to several ms
against a public server) — see [docs/ntp-sync.md](ntp-sync.md) for the full analysis of why this
matters and how it's mitigated. A failed NTP query is a hard error.

- Each side samples the server **8 times** and keeps the lowest-RTT exchange (least path
  asymmetry, standard NTP client practice), instead of trusting a single shot.
- Server resolution is **local-first**: without `--ntp-server`/`PBT_NTP_SERVER`, pb-tool probes
  `127.0.0.1` (cheap, short timeout) before falling back to `pool.ntp.org` — a local time daemon
  has a far more symmetric path, hence lower error.
- `--ntp-skip-loopback` (sender only, **off by default**) skips NTP entirely when `--host` is a
  loopback address — same physical clock as the receiver, true offset is 0, correction only adds
  noise. The decision travels to the receiver on the wire (`WireHeader` flag), so the receiver
  ignores its own offset for that run too; nothing needs to be passed to the receiver.
- `--no-ntp` (both sides) skips sync entirely; `e2e_delay_us` is then the raw, uncorrected
  `ts_received_ns - ts_sent_ns`.

| Variable | Default | Description |
|----------|---------|-------------|
| `PBT_NTP_SERVER` | (probe `127.0.0.1`, then `pool.ntp.org`) | SNTP server hostname, same as `--ntp-server` |
| `PBT_NTP_OFFSET_NS` | (unset) | Supply an offset directly; skips the network query (uncertainty reported as 0) |

---

## Warmup Phase

The first `warmup_s × rate` messages are transmitted with the warmup flag set in the `WireHeader`. The Receiver processes them normally but excludes them from summary statistics and percentiles. Absorbs connection setup, JIT, and buffer fill.

---

## Receiver Timeout

When no sentinel arrives within `duration + warmup + receiver_timeout_extra` seconds, the Receiver terminates and writes `msgs_sent: null` in `summary.json`. Increase `--receiver-timeout-extra` for high-latency links or slow senders.

---

## Zstd Dictionary

A pre-trained Zstd dictionary significantly improves compression ratio on small, repetitive IoT payloads. Both Sender and Receiver must use the same dictionary file.

```bash
# Train dictionary from representative payloads
zstd --train payloads/*.json -o payloads/dict.zstd

# Copy dict.zstd to both machines, then:
./build/app/pb-tool --mode sender   ... --zstd-dict payloads/dict.zstd
./build/app/pb-tool --mode receiver ... --zstd-dict payloads/dict.zstd
```

---

## Protobuf Custom Schema

The default schema (`proto/pbt_message.proto`) wraps raw bytes in a `PbtPayload` message. To benchmark a custom schema:

1. Replace `proto/pbt_message.proto` with your schema.
2. Update `src/serialization/ProtobufSerializer.cpp` to use your generated types.
3. Rebuild.

---

## Output Schema

### `packets.csv`

One row per received message (warmup excluded):

```
run_id, protocol, serializer, compression, zstd_dict, crc_ok,
seq_id, payload_size_bytes, wire_size_bytes,
ts_created_ns, ts_serialized_ns, ts_compressed_ns, ts_sent_ns,
ts_received_ns, ts_decompressed_ns, ts_deserialized_ns, ts_processed_ns,
ntp_offset_sender_ns, ntp_offset_receiver_ns,
ntp_uncertainty_sender_ns, ntp_uncertainty_receiver_ns, ntp_disabled,
e2e_delay_us, ntp_sync_uncertainty_us, serialization_us, compression_us, transport_us,
decompression_us, deserialization_us, processing_us,
jitter_us, is_out_of_order, is_duplicate, seq_gap, decode_ok, is_warmup, application_e2e_delay_us
```

Key derived columns:

- `e2e_delay_us = (ts_received_ns − ts_sent_ns + ntp_offset_receiver_ns − ntp_offset_sender_ns) / 1000`, or the raw uncorrected delta if `ntp_disabled = 1` (both offsets treated as 0 in that case regardless of their stored values)
- `ntp_sync_uncertainty_us` — ± band on `e2e_delay_us` from clock-sync error (sum of both sides' uncertainty, in µs); 0 when `ntp_disabled = 1`. See [docs/ntp-sync.md](ntp-sync.md) — don't trust `e2e_delay_us` at a finer resolution than this.
- `application_e2e_delay_us = (ts_deserialized_ns − ts_created_ns + ntp_offset_receiver_ns − ntp_offset_sender_ns) / 1000`, with the same offset suppression when `ntp_disabled = 1`. It measures raw-payload availability at the sender to successful decoding at the receiver. It includes serialization, compression, sender CRC/header preparation, communication, receiver copying/queue wait/CRC validation, decompression and deserialization. Payload generation/file reading (before `ts_created_ns`), decoded-value destruction, CSV logging and subsequent application logic are excluded. The decoded value is still alive at `ts_deserialized_ns`; this benchmark has no further application processing stage.
- `e2e_delay_us` and `transport_us` retain their existing sent→received meaning. These are software communication measurements: `ts_sent_ns` precedes wire assembly and the transport call; `ts_received_ns` is taken when a complete message reaches the common receiver handler (after transport framing/reassembly). They are not hardware network timestamps.
- Both cross-host latency metrics have the same `ntp_sync_uncertainty_us`. Startup SNTP correction assumes clock offsets remain stable during the run; clock drift or wall-clock adjustments can affect either metric. `--no-ntp` requires already synchronized clocks for cross-host comparisons.
- Application latency is valid only for `crc_ok = 1` and `decode_ok = 1`; failed packets retain zero placeholders and are excluded from aggregate latency statistics. Warmup packets are also excluded from aggregates.
- `jitter_us = |e2e_delay_us − previous_packet_e2e_delay_us|`
- `seq_gap > 0` → number of packets presumed lost before this one

### `summary.json`

Aggregated statistics: mean, stddev, min, max, p50, p95, p99, p99.9 for legacy communication `e2e`, application `application_e2e`, and each pipeline stage (`serialization`, `compression`, `transport`, `decompression`, `deserialization`). Also includes: `msgs_sent`, `msgs_received`, `packet_loss_pct`, `out_of_order_count`, `duplicate_count`, `crc_error_count`, `overflow_count`, `throughput_bytes_per_sec`, `throughput_msgs_per_sec`, and an `ntp` block (`server`, `disabled`, both sides' `*_offset_ns`/`*_uncertainty_ns`, `sync_uncertainty_us`) — see [docs/ntp-sync.md](ntp-sync.md).

`latency.application_e2e` also reports arrival-order jitter, computed between consecutive successfully decoded, non-warmup packets. Its percentiles are computed from individual application latency samples, not sums of stage percentiles. Older output files lack the new column/block; the analyzer displays N/A for that dimension. No additional CLI flag or wire-header change is required.
