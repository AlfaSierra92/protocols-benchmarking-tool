#include <gtest/gtest.h>
#include "pbt/core/BenchmarkConfig.hpp"
#include "pbt/core/BoundedBlockingQueue.hpp"
#include "pbt/core/InboundPacket.hpp"
#include "pbt/payload/RandomSource.hpp"
#include "pbt/serialization/NoneSerializer.hpp"
#include "pbt/compression/NoopCompressor.hpp"
#include "pbt/transport/ZmqTcpSender.hpp"
#include "pbt/transport/ZmqTcpReceiver.hpp"
#include <thread>
#include <chrono>

using namespace pbt;
using namespace std::chrono_literals;

TEST(ZmqTcpLoopback, PushPull50) {
    BenchmarkConfig cfg;
    cfg.protocol    = Protocol::ZmqTcp;
    cfg.host        = "127.0.0.1";
    cfg.port        = 19702;
    cfg.zmq_pattern = ZmqPattern::PushPull;

    BoundedBlockingQueue<InboundPacket> queue(1024);

    ZmqTcpReceiver receiver(cfg, queue);
    ASSERT_TRUE(receiver.bind().has_value());
    ASSERT_TRUE(receiver.start().has_value());
    std::this_thread::sleep_for(100ms);

    auto src = std::make_unique<RandomSource>(64);
    ZmqTcpSender sender(cfg, std::move(src),
                        std::make_unique<NoneSerializer>(),
                        std::make_unique<NoopCompressor>());
    ASSERT_TRUE(sender.connect().has_value());
    std::this_thread::sleep_for(50ms);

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
    EXPECT_GT(received, 0);
}

// PUB/SUB must deliver both with a topic (multipart) and without one (single frame).
class ZmqPubSub : public ::testing::TestWithParam<const char*> {};

TEST_P(ZmqPubSub, Delivers) {
    BenchmarkConfig cfg;
    cfg.protocol    = Protocol::ZmqTcp;
    cfg.host        = "127.0.0.1";
    cfg.port        = 19703;
    cfg.zmq_pattern = ZmqPattern::PubSub;
    cfg.zmq_topic   = GetParam();

    BoundedBlockingQueue<InboundPacket> queue(1024);
    ZmqTcpSender sender(cfg, std::make_unique<RandomSource>(64),
                        std::make_unique<NoneSerializer>(),
                        std::make_unique<NoopCompressor>());
    ASSERT_TRUE(sender.connect().has_value());  // PUB binds
    ZmqTcpReceiver receiver(cfg, queue);
    ASSERT_TRUE(receiver.bind().has_value());   // SUB connects + subscribes
    ASSERT_TRUE(receiver.start().has_value());
    std::this_thread::sleep_for(200ms);          // slow-joiner

    for (uint64_t i = 0; i < 20; ++i) ASSERT_TRUE(sender.send(i).has_value());
    std::this_thread::sleep_for(200ms);
    receiver.stop();
    sender.disconnect();
    queue.stop();

    int received = 0;
    while (auto pkt = queue.pop()) ++received;
    EXPECT_EQ(received, 20);
}

INSTANTIATE_TEST_SUITE_P(Topics, ZmqPubSub, ::testing::Values("", "bench"));
