#pragma once
#include "pbt/core/BenchmarkConfig.hpp"
#include <cstdlib>
#include <format>
#include <mqtt/connect_options.h>
#include <random>
#include <string>
#include <string_view>

// Added to paho-mqtt-c by cmake/patches/paho_tcp_nodelay.patch (process-wide, read when
// paho opens a socket).
extern "C" void Socket_setTcpNoDelay(int on);

namespace pbt::detail {

// Broker credentials from env only (MQTT_USER / MQTT_PASSWORD, see .env.example); never logged.
// Also applies cfg.mqtt_tcp_nodelay to the socket paho opens on the following connect().
inline mqtt::connect_options mqtt_connect_options(const BenchmarkConfig& cfg) {
    Socket_setTcpNoDelay(cfg.mqtt_tcp_nodelay);
    mqtt::connect_options opts;
    opts.set_clean_session(true);
    if (const char* u = std::getenv("MQTT_USER"); u && *u)     opts.set_user_name(u);
    if (const char* p = std::getenv("MQTT_PASSWORD"); p && *p) opts.set_password(p);
    return opts;
}

// Unique per process: a fixed id makes concurrent runs kick each other off the broker.
inline std::string mqtt_client_id(std::string_view role) {
    return std::format("pbt-{}-{:08x}", role, std::random_device{}());
}

}  // namespace pbt::detail
