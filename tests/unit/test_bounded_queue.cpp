#include <gtest/gtest.h>
#include "pbt/core/BoundedBlockingQueue.hpp"
#include <thread>

using namespace pbt;

TEST(BoundedBlockingQueue, BasicPushPop) {
    BoundedBlockingQueue<int> q(10);
    EXPECT_TRUE(q.try_push(42));
    auto v = q.pop();
    ASSERT_TRUE(v.has_value());
    EXPECT_EQ(*v, 42);
}

TEST(BoundedBlockingQueue, DropWhenFull) {
    BoundedBlockingQueue<int> q(1);
    EXPECT_TRUE(q.try_push(1));
    EXPECT_FALSE(q.try_push(2));  // full
    EXPECT_EQ(q.size(), 1u);
}

TEST(BoundedBlockingQueue, BlocksUntilItem) {
    BoundedBlockingQueue<int> q(10);
    std::optional<int> result;

    std::thread consumer([&] { result = q.pop(); });
    std::this_thread::sleep_for(std::chrono::milliseconds{20});
    q.try_push(99);
    consumer.join();

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, 99);
}

TEST(BoundedBlockingQueue, StopUnblocksConsumer) {
    BoundedBlockingQueue<int> q(10);
    std::optional<int> result{42};  // non-nullopt initial

    std::thread consumer([&] { result = q.pop(); });
    std::this_thread::sleep_for(std::chrono::milliseconds{20});
    q.stop();
    consumer.join();

    EXPECT_FALSE(result.has_value());  // nullopt after stop+empty
}

// Producer must never drop while the consumer holds the lock (only when full).
TEST(BoundedBlockingQueue, NoDropUnderContention) {
    constexpr int kN = 200'000;
    BoundedBlockingQueue<int> q(kN);
    int popped = 0;
    std::thread consumer([&] { while (q.pop()) ++popped; });
    int dropped = 0;
    for (int i = 0; i < kN; ++i) dropped += !q.try_push(i);
    q.stop();
    consumer.join();
    EXPECT_EQ(dropped, 0);
    EXPECT_EQ(popped, kN);
}
