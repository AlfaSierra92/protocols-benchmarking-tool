#pragma once
#include "Statistics.hpp"
#include "WelfordAccumulator.hpp"
#include "pbt/core/LatencyStats.hpp"
#include <random>
#include <vector>

namespace pbt {

// One latency dimension: exact moments (Welford) + Algorithm R reservoir for percentiles
// (bounded memory regardless of run length).
class LatencyAccumulator {
public:
    static constexpr std::size_t kReservoirCap = 100'000;

    void update(double x, std::mt19937_64& rng) {
        acc_.update(x);
        if (reservoir_.size() < kReservoirCap) {
            reservoir_.push_back(x);
        } else if (auto j = std::uniform_int_distribution<uint64_t>(0, acc_.count() - 1)(rng);
                   j < kReservoirCap) {
            reservoir_[j] = x;
        }
    }

    // Percentiles from the reservoir, mean/stddev/min/max exact. jitter_us left to the caller.
    [[nodiscard]] LatencyStats stats() const {
        auto sample = reservoir_;
        LatencyStats s = stats::compute(sample);
        s.mean_us   = acc_.mean();
        s.stddev_us = acc_.stddev();
        s.min_us    = acc_.min();
        s.max_us    = acc_.max();
        return s;
    }

private:
    WelfordAccumulator  acc_;
    std::vector<double> reservoir_;
};

}  // namespace pbt
