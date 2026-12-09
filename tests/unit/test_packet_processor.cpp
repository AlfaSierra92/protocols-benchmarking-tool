#include <gtest/gtest.h>
#include "pbt/compression/NoopCompressor.hpp"
#include "pbt/core/Crc32.hpp"
#include "pbt/data/CsvPacketWriter.hpp"
#include "pbt/metrics/PacketProcessor.hpp"
#include "pbt/serialization/NoneSerializer.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_map>

using namespace pbt;

namespace {

// Deserializer that rejects every payload whose first byte is 0xFF.
class PickySerializer final : public Serializer {
public:
    std::expected<Bytes, Error> serialize(std::span<const uint8_t> p) override {
        return Bytes(p.begin(), p.end());
    }
    std::expected<Bytes, Error> deserialize(std::span<const uint8_t> d) override {
        if (!d.empty() && d[0] == 0xFF) return std::unexpected(Error{"bad"});
        return Bytes(d.begin(), d.end());
    }
    SerFmt format() const noexcept override { return SerFmt::None; }
};

// Packet with e2e = e2e_us (ntp disabled), received at rx_ns.
InboundPacket make_pkt(uint64_t seq, int64_t rx_ns, int64_t e2e_us, uint8_t first_byte = 0) {
    InboundPacket p;
    p.wire_payload = Bytes{first_byte, 1, 2, 3};
    p.header.sequence_id   = seq;
    p.header.payload_size  = static_cast<uint32_t>(p.wire_payload.size());
    p.header.original_size = p.header.payload_size;
    p.header.payload_crc32 = crc32(p.wire_payload.data(), p.wire_payload.size());
    p.header.set_ntp_disabled();
    p.header.ts_sent_ns = rx_ns - e2e_us * 1000;
    p.ts_received = TimePoint{std::chrono::duration_cast<Clock::duration>(std::chrono::nanoseconds{rx_ns})};
    return p;
}

struct Fixture {
    BoundedBlockingQueue<InboundPacket> queue{1024};
    PickySerializer ser;
    NoopCompressor  cmp;
    std::filesystem::path csv = std::filesystem::temp_directory_path() / "pbt_test_packets.csv";
    CsvPacketWriter writer{csv, CsvRowContext{}};
    BenchmarkConfig cfg;
    PacketProcessor proc{queue, ser, cmp, writer, cfg};

    RunResult run(std::vector<InboundPacket> pkts) {
        proc.start();
        for (auto& p : pkts) EXPECT_TRUE(queue.try_push(std::move(p)));
        proc.stop();  // drains + joins
        return proc.finalize();
    }
};

}  // namespace

// Jitter must follow arrival order: e2e 10,30,10,30 → |Δ| = 20 each, not the sorted-array artifact.
TEST(PacketProcessor, JitterInArrivalOrder) {
    Fixture f;
    auto r = f.run({make_pkt(0, 1'000'000, 10), make_pkt(1, 2'000'000, 30),
                    make_pkt(2, 3'000'000, 10), make_pkt(3, 4'000'000, 30)});
    EXPECT_NEAR(r.e2e.jitter_us, 20.0, 1e-9);
    EXPECT_NEAR(r.e2e.mean_us, 20.0, 1e-9);
    EXPECT_NEAR(r.transport.mean_us, r.e2e.mean_us, 1e-9);
}

TEST(PacketProcessor, UndecodablePacketExcludedFromStats) {
    Fixture f;
    auto r = f.run({make_pkt(0, 1'000'000, 10), make_pkt(1, 2'000'000, 99, 0xFF),
                    make_pkt(2, 3'000'000, 10)});
    EXPECT_EQ(r.decode_error_count, 1u);
    EXPECT_EQ(r.msgs_received, 3u);
    EXPECT_NEAR(r.e2e.min_us, 10.0, 1e-9);  // no zero-filled sample
    EXPECT_NEAR(r.e2e.max_us, 10.0, 1e-9);
}

TEST(PacketProcessor, Throughput) {
    Fixture f;
    // 11 packets, 1 ms apart → 10 intervals over 10 ms = 1000 msg/s
    std::vector<InboundPacket> pkts;
    for (uint64_t i = 0; i <= 10; ++i)
        pkts.push_back(make_pkt(i, 1'000'000 + static_cast<int64_t>(i) * 1'000'000, 10));
    auto r = f.run(std::move(pkts));
    EXPECT_NEAR(r.throughput_msgs_per_sec, 1000.0, 1e-6);
    EXPECT_NEAR(r.throughput_bytes_per_sec, 1000.0 * (sizeof(WireHeader) + 4), 1e-6);
}

// Every latency dimension gets percentiles in summary.json, not just e2e.
TEST(PacketProcessor, PercentilesForAllDimensions) {
    Fixture f;
    std::vector<InboundPacket> pkts;
    for (uint64_t i = 0; i < 100; ++i) {
        auto p = make_pkt(i, 1'000'000 + static_cast<int64_t>(i) * 1'000'000, 10);
        p.header.ts_created_ns    = 0;
        p.header.ts_serialized_ns = static_cast<int64_t>(i + 1) * 1000;  // 1..100 µs
        p.header.ts_compressed_ns = p.header.ts_serialized_ns;
        pkts.push_back(std::move(p));
    }
    auto r = f.run(std::move(pkts));
    EXPECT_NEAR(r.serialization.p50_us, 50.5, 1e-9);
    EXPECT_NEAR(r.serialization.p99_us, 99.01, 1e-9);
    EXPECT_NEAR(r.serialization.max_us, 100.0, 1e-9);
    EXPECT_NEAR(r.e2e.p50_us, 10.0, 1e-9);
}

namespace {
using CsvRow = std::unordered_map<std::string, std::string>;
std::vector<CsvRow> read_rows(Fixture& f) {
    f.writer.flush();
    std::ifstream in(f.csv);
    std::string line, cell;
    std::getline(in, line);
    std::istringstream headers(line);
    std::vector<std::string> names;
    while (std::getline(headers, cell, ',')) names.push_back(cell);
    std::vector<CsvRow> rows;
    while (std::getline(in, line)) {
        std::istringstream values(line);
        CsvRow row;
        size_t i = 0;
        while (std::getline(values, cell, ',')) {
            EXPECT_LT(i, names.size());
            if (i < names.size()) row[names[i++]] = cell;
        }
        EXPECT_EQ(i, names.size());
        rows.push_back(std::move(row));
    }
    return rows;
}
}

TEST(PacketProcessor, ApplicationLatencyIncludesSenderAndReceiverPipeline) {
    // Check NTP-enabled and disabled paths, including nonzero stored offsets.
    for (bool disabled : {false, true}) {
        Fixture f;
        const auto rx = now_ns() - 10'000'000; // includes a known receiver queue wait
        auto p = make_pkt(0, rx, 1000);
        p.header.flags = disabled ? 0x08u : 0;
        p.header.ntp_offset_ns = 50'000;
        p.receiver_ntp_offset_ns = 10'000;
        p.header.ntp_uncertainty_ns = 3000;
        p.receiver_ntp_uncertainty_ns = 2000;
        p.header.ts_created_ns = p.header.ts_sent_ns - 700'000;
        p.header.ts_serialized_ns = p.header.ts_created_ns + 400'000;
        p.header.ts_compressed_ns = p.header.ts_serialized_ns + 200'000;
        const auto r = f.run({p});
        const auto rows = read_rows(f);
        ASSERT_EQ(rows.size(), 1u);
        const auto& row = rows.front();
        const auto ready = std::stoll(row.at("ts_deserialized_ns"));
        const double correction = disabled ? 0.0 : -40.0;
        const double expected = ns_to_us(ready - p.header.ts_created_ns) + correction;
        EXPECT_NEAR(std::stod(row.at("application_e2e_delay_us")), expected, 0.00051);
        EXPECT_NEAR(r.application_e2e.mean_us, expected, 1e-6);
        EXPECT_NEAR(r.application_e2e.p99_us, expected, 1e-6);
        EXPECT_NEAR(r.e2e.mean_us, 1000.0 + correction, 1e-6);
        EXPECT_DOUBLE_EQ(r.transport.mean_us, r.e2e.mean_us);
        EXPECT_GT(r.application_e2e.mean_us, r.e2e.mean_us + 10'000.0);
        EXPECT_NEAR(r.serialization.mean_us, 400.0, 1e-6);
        EXPECT_NEAR(r.compression.mean_us, 200.0, 1e-6);
        EXPECT_DOUBLE_EQ(r.ntp_sync_uncertainty_us, disabled ? 0.0 : 5.0);
        const auto j = r.to_json();
        EXPECT_DOUBLE_EQ(j["latency"]["application_e2e"]["mean_us"].get<double>(), expected);
    }
}

TEST(PacketProcessor, ApplicationStatsExcludeFailuresAndWarmup) {
    Fixture f;
    const auto rx = now_ns() - 10'000'000;
    auto good = make_pkt(0, rx, 10);
    good.header.ts_created_ns = good.header.ts_sent_ns - 500'000;
    auto warm = good;
    warm.header.set_warmup();
    warm.header.ts_created_ns -= 1'000'000'000;
    auto bad_crc = good;
    bad_crc.header.payload_crc32 ^= 1;
    auto bad_decode = make_pkt(2, rx, 10, 0xFF);
    const auto r = f.run({good, warm, bad_crc, bad_decode});
    const auto rows = read_rows(f);
    ASSERT_EQ(rows.size(), 4u);
    EXPECT_EQ(r.crc_error_count, 1u);
    EXPECT_EQ(r.decode_error_count, 1u);
    EXPECT_NEAR(r.application_e2e.mean_us,
                std::stod(rows[0].at("application_e2e_delay_us")), 0.00051);
    EXPECT_DOUBLE_EQ(r.application_e2e.min_us, r.application_e2e.max_us);
    EXPECT_DOUBLE_EQ(r.application_e2e.jitter_us, 0.0);
    EXPECT_EQ(rows[2].at("decode_ok"), "0");
    EXPECT_EQ(rows[3].at("decode_ok"), "0");
    EXPECT_EQ(std::stod(rows[2].at("application_e2e_delay_us")), 0.0);
    EXPECT_EQ(std::stod(rows[3].at("application_e2e_delay_us")), 0.0);
}
