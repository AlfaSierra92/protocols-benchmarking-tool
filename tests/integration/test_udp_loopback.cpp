#include <gtest/gtest.h>
#include "pbt/core/BenchmarkConfig.hpp"
#include "pbt/core/BoundedBlockingQueue.hpp"
#include "pbt/core/InboundPacket.hpp"
#include "pbt/payload/RandomSource.hpp"
#include "pbt/serialization/NoneSerializer.hpp"
#include "pbt/compression/NoopCompressor.hpp"
#include "pbt/transport/UdpSender.hpp"
#include "pbt/transport/UdpReceiver.hpp"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <thread>
#include <chrono>

using namespace pbt;
using namespace std::chrono_literals;

TEST(UdpLoopback, SendReceive50) {
    BenchmarkConfig cfg;
    cfg.protocol = Protocol::Udp;
    cfg.host     = "127.0.0.1";
    cfg.port     = 19701;
    cfg.udp_mtu  = 1472;

    BoundedBlockingQueue<InboundPacket> queue(1024);

    UdpReceiver receiver(cfg, queue);
    ASSERT_TRUE(receiver.bind().has_value());
    ASSERT_TRUE(receiver.start().has_value());
    std::this_thread::sleep_for(50ms);

    auto src = std::make_unique<RandomSource>(64);
    UdpSender sender(cfg, std::move(src),
                     std::make_unique<NoneSerializer>(),
                     std::make_unique<NoopCompressor>());
    ASSERT_TRUE(sender.connect().has_value());

    constexpr int kMsgs = 50;
    for (int i = 0; i < kMsgs; ++i) {
        auto r = sender.send(static_cast<uint64_t>(i));
        ASSERT_TRUE(r.has_value()) << r.error().message;
    }
    sender.disconnect();

    std::this_thread::sleep_for(200ms);
    receiver.stop();
    queue.stop();

    int received = 0;
    while (auto pkt = queue.pop()) ++received;
    // UDP may lose some on loopback, but not all
    EXPECT_GT(received, 0);
}

// Every datagram (FragmentHeader included) must fit in udp_mtu, at and around the boundary.
TEST(UdpLoopback, DatagramsNeverExceedMtu) {
    BenchmarkConfig cfg;
    cfg.protocol = Protocol::Udp;
    cfg.host     = "127.0.0.1";
    cfg.port     = 19702;
    cfg.udp_mtu  = 300;

    int rx = ::socket(AF_INET, SOCK_DGRAM, 0);
    ASSERT_GE(rx, 0);
    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port        = htons(cfg.port);
    ASSERT_EQ(::bind(rx, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)), 0);
    timeval tv{0, 200'000};
    setsockopt(rx, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    const std::size_t max_data = cfg.udp_mtu - sizeof(FragmentHeader);
    for (std::size_t wire : {max_data, max_data + 1}) {
        UdpSender sender(cfg, std::make_unique<RandomSource>(wire - sizeof(WireHeader)),
                         std::make_unique<NoneSerializer>(),
                         std::make_unique<NoopCompressor>());
        ASSERT_TRUE(sender.connect().has_value());
        ASSERT_TRUE(sender.send(0).has_value());
        sender.disconnect();
        uint8_t buf[65536];
        int n_dgrams = 0;
        ssize_t n;
        while ((n = ::recv(rx, buf, sizeof(buf), 0)) > 0) {
            EXPECT_LE(static_cast<std::size_t>(n), cfg.udp_mtu);
            ++n_dgrams;
        }
        EXPECT_EQ(n_dgrams, wire == max_data ? 1 : 2);
    }
    ::close(rx);
}

// ntp_disabled flag follows NtpInfo::disabled, not offset == 0.
TEST(UdpLoopback, NtpDisabledFlagExplicit) {
    BenchmarkConfig cfg;
    cfg.protocol = Protocol::Udp;
    cfg.host     = "127.0.0.1";
    cfg.port     = 19705;
    for (bool disabled : {true, false}) {
        UdpSender sender(cfg, std::make_unique<RandomSource>(16),
                         std::make_unique<NoneSerializer>(),
                         std::make_unique<NoopCompressor>(),
                         NtpInfo{0, 0, disabled});
        ASSERT_TRUE(sender.connect().has_value());
        auto h = sender.send(0);
        ASSERT_TRUE(h.has_value());
        EXPECT_EQ(h->is_ntp_disabled(), disabled);
    }
}
