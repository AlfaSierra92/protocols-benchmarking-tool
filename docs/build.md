# Build

## Prerequisites

| Requirement | Minimum version | Notes |
|-------------|----------------|-------|
| CMake | 3.28 | Required for `FetchContent` and C++23 support |
| C++ compiler | GCC 13 / Clang 16 / Apple Clang 15 | Full C++23 (`std::expected`, `std::jthread`, `std::format`) |
| Internet access | — | FetchContent downloads all dependencies at configure time |

All third-party libraries are fetched automatically — no manual installation required:

| Library | Purpose |
|---------|---------|
| `nlohmann_json` | JSON config parsing and output |
| `yaml-cpp` | YAML payload loading |
| `spdlog` | Structured logging |
| `GoogleTest` | Unit and integration tests |
| `protobuf` | Protobuf serialization + `protoc` |
| `zstd` | Zstd compression |
| `libzmq` + `cppzmq` | ZeroMQ transport |
| `paho-mqtt-cpp` (+ bundled `paho-mqtt-c`) | MQTT transport |
| `tinycbor` | CBOR serialization |

## Build Commands

### macOS (Apple Silicon or Intel)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(sysctl -n hw.logicalcpu)
```

On arm64-only builds (Apple Silicon, default) `cmake/FetchDependencies.cmake` strips Abseil's
`-Xarch_x86_64 -maes/-msse4.1` flags, which Apple Clang ≥ 17 rejects. Intel and universal
(`-DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"`) builds keep them.

### Linux (x86_64 / aarch64)

```bash
# Debian/Ubuntu ≥ 24.04: GCC 13 + CMake 3.28
sudo apt-get install -y build-essential cmake git
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

### ARM cross-compile (from x86_64 Linux)

```bash
cmake -B build-arm -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_TOOLCHAIN_FILE=cmake/arm-toolchain.cmake
cmake --build build-arm -j$(nproc)
```

The output binary is `build/app/pb-tool` (or `build-arm/app/pb-tool` for cross-compiled).

## Running Tests

```bash
ctest --test-dir build --output-on-failure
```

Build note: paho-mqtt-c is patched at configure time (`cmake/patches/paho_tcp_nodelay.patch`,
applied by `cmake/ApplyPatch.cmake`, idempotent) to add the opt-in `mqtt_tcp_nodelay` switch.
A build directory configured before the patch existed picks it up on the next `cmake -B build`.

MQTT integration tests require a running broker; without `MQTT_HOST`/`MQTT_PORT` they are
skipped. A throwaway Mosquitto (Docker) is enough:

```bash
# anonymous broker → QoS 0/1/2 delivery + sentinel tests
mkdir -p /tmp/mq && printf 'listener 1883\nallow_anonymous true\n' > /tmp/mq/mosquitto.conf
docker run -d --rm --name pbt-mqtt -p 1883:1883 -v /tmp/mq:/mosquitto/config eclipse-mosquitto:2
export MQTT_HOST=localhost MQTT_PORT=1883
ctest --test-dir build --output-on-failure -R Mqtt
docker stop pbt-mqtt
```

The credential test (`MqttAuth.CredentialsFromEnv`) additionally needs a broker with
`allow_anonymous false` + `password_file` on `MQTT_AUTH_PORT`, and `MQTT_USER`/`MQTT_PASSWORD`
set to a valid account (keep them in `.env`, never in the repo).

## Environment Variables

| Variable | Default | Description |
|----------|---------|-------------|
| `PBT_OUTPUT_DIR` | `./results` | Base directory for run output |
| `PBT_NTP_SERVER` | (probe `127.0.0.1`, then `pool.ntp.org`) | SNTP server hostname, same as `--ntp-server` |
| `PBT_NTP_OFFSET_NS` | (unset) | Manual NTP offset; skips the network query |
| `MQTT_HOST` | `localhost` | Used by integration tests |
| `MQTT_PORT` | `1883` | Used by integration tests (anonymous broker) |
| `MQTT_AUTH_PORT` | (unset) | Integration tests: broker requiring credentials |
| `MQTT_USER` / `MQTT_PASSWORD` | (unset) | Broker credentials, read by sender/receiver at connect |

Copy `.env.example` to `.env` and export variables before running:

```bash
cp .env.example .env
# edit .env
export $(grep -v '^#' .env | xargs)
```
