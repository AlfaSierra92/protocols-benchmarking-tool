#include <gtest/gtest.h>
#include "pbt/core/BenchmarkConfig.hpp"

using namespace pbt;

TEST(BenchmarkConfig, RoundTrip) {
    BenchmarkConfig cfg;
    cfg.protocol    = Protocol::Udp;
    cfg.serializer  = SerFmt::Protobuf;
    cfg.compression = Compression::Zstd;
    cfg.host        = "192.168.1.1";
    cfg.port        = 5000;
    cfg.duration_s  = 60;
    cfg.mqtt_tcp_nodelay = true;
    cfg.metadata["env"] = "lab";

    auto j   = cfg.to_json();
    auto res = BenchmarkConfig::from_json(j);
    ASSERT_TRUE(res.has_value()) << res.error().message;
    EXPECT_EQ(res->protocol,    cfg.protocol);
    EXPECT_EQ(res->serializer,  cfg.serializer);
    EXPECT_EQ(res->compression, cfg.compression);
    EXPECT_EQ(res->host,        cfg.host);
    EXPECT_EQ(res->port,        cfg.port);
    EXPECT_EQ(res->duration_s,  cfg.duration_s);
    EXPECT_EQ(res->mqtt_tcp_nodelay, cfg.mqtt_tcp_nodelay);
    EXPECT_EQ(res->metadata,    cfg.metadata);
}

// Configs written before mqtt_tcp_nodelay existed keep paho's default (Nagle on).
TEST(BenchmarkConfig, MqttTcpNoDelayDefaultsOff) {
    auto res = BenchmarkConfig::from_json(nlohmann::json{{"protocol", "mqtt_tcp"}});
    ASSERT_TRUE(res.has_value()) << res.error().message;
    EXPECT_FALSE(res->mqtt_tcp_nodelay);
}

TEST(BenchmarkConfig, CborBinaryRejected) {
    BenchmarkConfig cfg;
    cfg.serializer    = SerFmt::Cbor;
    cfg.payload_format = PayloadFmt::Binary;
    auto v = cfg.validate();
    EXPECT_FALSE(v.has_value());
}

TEST(BenchmarkConfig, CborRandomRejected) {
    BenchmarkConfig cfg;
    cfg.serializer    = SerFmt::Cbor;
    cfg.payload_format = PayloadFmt::Random;
    EXPECT_FALSE(cfg.validate().has_value());
}

TEST(BenchmarkConfig, CborJsonAccepted) {
    BenchmarkConfig cfg;
    cfg.serializer    = SerFmt::Cbor;
    cfg.payload_format = PayloadFmt::Json;
    EXPECT_TRUE(cfg.validate().has_value());
}

// CborSerializer parses JSON; yaml/kv records are not JSON → every send would fail.
TEST(BenchmarkConfig, CborYamlKvRejected) {
    BenchmarkConfig cfg;
    cfg.serializer = SerFmt::Cbor;
    for (auto f : {PayloadFmt::Yaml, PayloadFmt::Kv}) {
        cfg.payload_format = f;
        EXPECT_FALSE(cfg.validate().has_value());
    }
}

TEST(BenchmarkConfig, UdpMtuBounds) {
    BenchmarkConfig cfg;
    cfg.udp_mtu = 65507;
    EXPECT_TRUE(cfg.validate().has_value());
    cfg.udp_mtu = 65508;
    EXPECT_FALSE(cfg.validate().has_value());
    cfg.udp_mtu = 104;  // 80 + 24: no room for data
    EXPECT_FALSE(cfg.validate().has_value());
}
