#include <gtest/gtest.h>
#include "pbt/core/BenchmarkConfig.hpp"
#include "pbt/core/BoundedBlockingQueue.hpp"
#include "pbt/core/InboundPacket.hpp"
#include "pbt/payload/RandomSource.hpp"
#include "pbt/serialization/NoneSerializer.hpp"
#include "pbt/compression/NoopCompressor.hpp"
#include "pbt/transport/MqttTcpSender.hpp"
#include "pbt/transport/MqttTcpReceiver.hpp"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <optional>
#include <string>
#include <thread>
#include <vector>

using namespace pbt;
using namespace std::chrono_literals;

// Broker endpoints come from env (see docs/build.md):
//   MQTT_HOST + MQTT_PORT         anonymous broker
//   MQTT_HOST + MQTT_AUTH_PORT    broker requiring MQTT_USER / MQTT_PASSWORD
namespace {

std::optional<BenchmarkConfig> broker_cfg(const char* port_env) {
    const char* host = std::getenv("MQTT_HOST");
    const char* port = std::getenv(port_env);
    if (!host || !port) return std::nullopt;
    BenchmarkConfig cfg;
    cfg.protocol   = Protocol::MqttTcp;
    cfg.host       = host;
    cfg.port       = static_cast<uint16_t>(std::stoi(port));
    cfg.mqtt_topic = "pbt/test/loopback";
    return cfg;
}

MqttTcpSender make_sender(const BenchmarkConfig& cfg) {
    return MqttTcpSender(cfg, std::make_unique<RandomSource>(64),
                         std::make_unique<NoneSerializer>(),
                         std::make_unique<NoopCompressor>());
}

// Sets an env var for the scope; restores the previous value (or unsets) on exit.
class ScopedEnv {
public:
    ScopedEnv(const char* name, const char* value) : name_(name) {
        if (const char* old = std::getenv(name)) old_ = old;
        value ? ::setenv(name, value, 1) : ::unsetenv(name);
    }
    ~ScopedEnv() { old_ ? ::setenv(name_, old_->c_str(), 1) : ::unsetenv(name_); }
private:
    const char*                name_;
    std::optional<std::string> old_;
};

// TCP_NODELAY of every socket in this process connected to the broker port.
std::vector<int> nodelay_of_sockets_to(uint16_t port) {
    rlimit lim{};
    ::getrlimit(RLIMIT_NOFILE, &lim);
    std::vector<int> out;
    for (int fd = 0; fd < static_cast<int>(std::min<rlim_t>(lim.rlim_cur, 4096)); ++fd) {
        sockaddr_storage peer{};
        socklen_t len = sizeof(peer);
        if (::getpeername(fd, reinterpret_cast<sockaddr*>(&peer), &len) != 0) continue;
        const auto peer_port = peer.ss_family == AF_INET6
            ? reinterpret_cast<sockaddr_in6*>(&peer)->sin6_port
            : reinterpret_cast<sockaddr_in*>(&peer)->sin_port;
        if (ntohs(peer_port) != port) continue;
        int v = 0;
        socklen_t vlen = sizeof(v);
        if (::getsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &v, &vlen) == 0) out.push_back(v != 0);
    }
    return out;
}

}  // namespace

// Every QoS: all messages delivered (QoS 0 on a local broker included), sentinel received.
class MqttQos : public ::testing::TestWithParam<QoS> {};

TEST_P(MqttQos, DeliversAllAndSentinel) {
    auto cfg = broker_cfg("MQTT_PORT");
    if (!cfg) GTEST_SKIP() << "MQTT_HOST/MQTT_PORT not set";
    cfg->mqtt_qos = GetParam();

    BoundedBlockingQueue<InboundPacket> queue(1024);
    MqttTcpReceiver receiver(*cfg, queue);
    ASSERT_TRUE(receiver.bind().has_value());
    ASSERT_TRUE(receiver.start().has_value());

    auto sender = make_sender(*cfg);
    ASSERT_TRUE(sender.connect().has_value());

    constexpr uint64_t kMsgs = 20;
    for (uint64_t i = 0; i < kMsgs; ++i) {
        auto r = sender.send(i);
        ASSERT_TRUE(r.has_value()) << r.error().message;
    }
    ASSERT_TRUE(sender.send_sentinel(kMsgs).has_value());

    const auto deadline = std::chrono::steady_clock::now() + 5s;
    while (!receiver.sentinel_received() && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(10ms);
    sender.disconnect();
    receiver.stop();
    queue.stop();

    ASSERT_TRUE(receiver.sentinel_received());
    EXPECT_EQ(receiver.msgs_sent_from_sentinel(), kMsgs);
    uint64_t received = 0;
    while (auto pkt = queue.pop()) ++received;
    EXPECT_EQ(received, kMsgs);
}

INSTANTIATE_TEST_SUITE_P(AllQos, MqttQos,
                         ::testing::Values(QoS::AtMostOnce, QoS::AtLeastOnce, QoS::ExactlyOnce),
                         [](const auto& info) { return "QoS" + to_string(info.param); });

// mqtt_tcp_nodelay reaches the socket paho opens (cmake/patches/paho_tcp_nodelay.patch).
TEST(MqttTcpNoDelay, AppliedToClientSocket) {
    auto cfg = broker_cfg("MQTT_PORT");
    if (!cfg) GTEST_SKIP() << "MQTT_HOST/MQTT_PORT not set";
    for (bool on : {false, true}) {
        cfg->mqtt_tcp_nodelay = on;
        auto sender = make_sender(*cfg);
        ASSERT_TRUE(sender.connect().has_value());
        const auto socks = nodelay_of_sockets_to(cfg->port);
        sender.disconnect();
        ASSERT_EQ(socks.size(), 1u);
        EXPECT_EQ(socks[0], on ? 1 : 0) << "mqtt_tcp_nodelay=" << on;
    }
}

// Credentials are read from MQTT_USER / MQTT_PASSWORD at connect time.
TEST(MqttAuth, CredentialsFromEnv) {
    auto cfg = broker_cfg("MQTT_AUTH_PORT");
    if (!cfg || !std::getenv("MQTT_USER") || !std::getenv("MQTT_PASSWORD"))
        GTEST_SKIP() << "MQTT_HOST/MQTT_AUTH_PORT/MQTT_USER/MQTT_PASSWORD not set";

    {
        auto sender = make_sender(*cfg);
        EXPECT_TRUE(sender.connect().has_value());
        sender.disconnect();
    }
    {
        ScopedEnv wrong("MQTT_PASSWORD", "definitely-wrong");
        auto sender = make_sender(*cfg);
        EXPECT_FALSE(sender.connect().has_value());
    }
    {
        ScopedEnv no_user("MQTT_USER", nullptr);
        ScopedEnv no_pass("MQTT_PASSWORD", nullptr);
        auto sender = make_sender(*cfg);
        EXPECT_FALSE(sender.connect().has_value());
    }
}
