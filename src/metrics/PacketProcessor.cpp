#include "pbt/metrics/PacketProcessor.hpp"
#include "pbt/metrics/Statistics.hpp"
#include "pbt/core/Crc32.hpp"
#include "pbt/core/WireHeader.hpp"
#include "pbt/data/CsvPacketWriter.hpp"
#include "pbt/serialization/Serializer.hpp"
#include "pbt/compression/Compressor.hpp"
#include <random>

namespace pbt {

PacketProcessor::PacketProcessor(BoundedBlockingQueue<InboundPacket>& queue,
                                  Serializer&        ser,
                                  Compressor&        cmp,
                                  CsvPacketWriter&   writer,
                                  const BenchmarkConfig& cfg)
    : queue_(queue), ser_(ser), cmp_(cmp), writer_(writer), cfg_(cfg) {
    reservoir_e2e_us_.reserve(kReservoirCap);
}

void PacketProcessor::start() {
    thread_ = std::jthread([this] { process_loop(); });
}

// Drains remaining items, then joins: finalize() must not race the processing thread.
void PacketProcessor::stop() {
    queue_.stop();
    if (thread_.joinable()) thread_.join();
}

PacketMetrics PacketProcessor::compute(InboundPacket& pkt) {
    PacketMetrics m;
    m.seq_id        = pkt.header.sequence_id;
    m.is_warmup     = pkt.header.is_warmup();
    m.wire_size_bytes = static_cast<uint32_t>(
        sizeof(WireHeader) + pkt.wire_payload.size());
    m.payload_size_bytes = pkt.header.original_size;

    // Copy timestamps from header
    m.ts_created_ns      = pkt.header.ts_created_ns;
    m.ts_serialized_ns   = pkt.header.ts_serialized_ns;
    m.ts_compressed_ns   = pkt.header.ts_compressed_ns;
    m.ts_sent_ns         = pkt.header.ts_sent_ns;
    m.ntp_offset_sender_ns       = pkt.header.ntp_offset_ns;
    m.ntp_offset_receiver_ns     = pkt.receiver_ntp_offset_ns;
    m.ntp_uncertainty_sender_ns  = pkt.header.ntp_uncertainty_ns;
    m.ntp_uncertainty_receiver_ns = pkt.receiver_ntp_uncertainty_ns;
    m.ntp_disabled       = pkt.header.is_ntp_disabled();

    m.ts_received_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                           pkt.ts_received.time_since_epoch()).count();

    if (!ntp_captured_) {
        ntp_captured_ = true;
        ntp_sender_offset_ns_       = m.ntp_offset_sender_ns;
        ntp_receiver_offset_ns_     = m.ntp_offset_receiver_ns;
        ntp_sender_uncertainty_ns_  = m.ntp_uncertainty_sender_ns;
        ntp_receiver_uncertainty_ns_ = m.ntp_uncertainty_receiver_ns;
        ntp_disabled_                = m.ntp_disabled;
    }

    // CRC32 validation
    m.crc_ok = (crc32(pkt.wire_payload.data(), pkt.wire_payload.size())
                == pkt.header.payload_crc32);
    if (!m.crc_ok) {
        ++crc_errors_;
        m.ts_processed_ns = now_ns();
        return m;
    }

    // Decompress + deserialize (stamp start here: excludes queue wait and CRC)
    const int64_t ts_decomp_start_ns = now_ns();
    auto decomp = cmp_.decompress(pkt.wire_payload, pkt.header.original_size);
    m.ts_decompressed_ns = now_ns();
    if (decomp) {
        m.decode_ok          = ser_.deserialize(*decomp).has_value();
        m.ts_deserialized_ns = now_ns();
    }
    m.ts_processed_ns = now_ns();
    if (!m.decode_ok) {
        ++decode_errors_;
        return m;
    }

    // Derived latencies (µs)
    m.serialization_us   = ns_to_us(m.ts_serialized_ns   - m.ts_created_ns);
    m.compression_us     = ns_to_us(m.ts_compressed_ns   - m.ts_serialized_ns);
    m.decompression_us   = ns_to_us(m.ts_decompressed_ns - ts_decomp_start_ns);
    m.deserialization_us = ns_to_us(m.ts_deserialized_ns - m.ts_decompressed_ns);
    m.processing_us      = ns_to_us(m.ts_processed_ns    - m.ts_deserialized_ns);

    m.e2e_delay_us = compute_e2e_delay_us(m.ts_received_ns, m.ts_sent_ns,
                                           m.ntp_offset_sender_ns, m.ntp_offset_receiver_ns,
                                           m.ntp_disabled);
    m.transport_us = m.e2e_delay_us;
    m.ntp_sync_uncertainty_us = m.ntp_disabled ? 0.0
        : ns_to_us(m.ntp_uncertainty_sender_ns + m.ntp_uncertainty_receiver_ns);

    // OOO / duplicate / gap detection
    if (first_packet_) {
        first_packet_  = false;
        last_seq_id_   = m.seq_id;
    } else if (m.seq_id < last_seq_id_) {
        m.is_out_of_order = true;
        ++out_of_order_;
    } else if (m.seq_id == last_seq_id_) {
        m.is_duplicate = true;
        ++duplicates_;
    } else {
        m.seq_gap = static_cast<int64_t>(m.seq_id - last_seq_id_ - 1);
        total_seq_gap_ += static_cast<uint64_t>(m.seq_gap);
        last_seq_id_ = m.seq_id;
    }

    // Jitter: |Δe2e| between consecutive measured packets in arrival order (first one has none)
    if (!m.is_warmup) {
        if (have_last_e2e_) m.jitter_us = std::abs(m.e2e_delay_us - last_e2e_delay_us_);
        last_e2e_delay_us_ = m.e2e_delay_us;
    }

    return m;
}

void PacketProcessor::process_loop() {
    std::mt19937_64 rng{std::random_device{}()};

    while (auto opt = queue_.pop()) {
        auto m = compute(*opt);
        writer_.write_row(m);
        ++msgs_received_;

        if (m.is_warmup || !m.decode_ok) continue;  // warmup / undecodable excluded from stats

        if (have_last_e2e_) jitter_acc_.update(m.jitter_us);
        have_last_e2e_ = true;
        e2e_acc_.update(m.e2e_delay_us);
        ser_acc_.update(m.serialization_us);
        cmp_acc_.update(m.compression_us);
        decomp_acc_.update(m.decompression_us);
        deser_acc_.update(m.deserialization_us);

        // Throughput window
        if (rx_count_++ == 0) first_rx_ns_ = m.ts_received_ns;
        else                  rx_bytes_after_first_ += m.wire_size_bytes;
        last_rx_ns_ = m.ts_received_ns;

        // Algorithm R reservoir sampling (percentiles only)
        ++reservoir_count_;
        if (reservoir_e2e_us_.size() < kReservoirCap) {
            reservoir_e2e_us_.push_back(m.e2e_delay_us);
        } else {
            std::uniform_int_distribution<uint64_t> dist(0, reservoir_count_ - 1);
            if (auto j = dist(rng); j < kReservoirCap) reservoir_e2e_us_[j] = m.e2e_delay_us;
        }
    }
}

RunResult PacketProcessor::finalize() const {
    RunResult r;
    r.config                  = cfg_;
    r.msgs_sent               = msgs_sent_;
    r.msgs_received           = msgs_received_;
    r.out_of_order_count      = out_of_order_;
    r.duplicate_count         = duplicates_;
    r.crc_error_count         = crc_errors_;
    r.decode_error_count      = decode_errors_;
    r.total_seq_gap           = total_seq_gap_;
    r.overflow_count          = overflow_count_;
    r.fragment_timeout_count  = fragment_timeout_count_;

    r.ntp_disabled                  = ntp_disabled_;
    r.ntp_sender_offset_ns          = ntp_sender_offset_ns_;
    r.ntp_receiver_offset_ns        = ntp_receiver_offset_ns_;
    r.ntp_sender_uncertainty_ns     = ntp_sender_uncertainty_ns_;
    r.ntp_receiver_uncertainty_ns   = ntp_receiver_uncertainty_ns_;
    r.ntp_sync_uncertainty_us       = ntp_disabled_ ? 0.0
        : ns_to_us(ntp_sender_uncertainty_ns_ + ntp_receiver_uncertainty_ns_);

    if (msgs_sent_.has_value() && *msgs_sent_ > 0) {
        uint64_t sent = *msgs_sent_;
        r.packet_loss_pct = 100.0 * (1.0 - static_cast<double>(msgs_received_)
                                          / static_cast<double>(sent));
    }

    // Throughput over measured arrival window ((n-1) intervals between n arrivals)
    if (rx_count_ > 1 && last_rx_ns_ > first_rx_ns_) {
        const double span_s = static_cast<double>(last_rx_ns_ - first_rx_ns_) / 1e9;
        r.throughput_msgs_per_sec  = static_cast<double>(rx_count_ - 1) / span_s;
        r.throughput_bytes_per_sec = static_cast<double>(rx_bytes_after_first_) / span_s;
    }

    auto fill = [](LatencyStats& ls, const WelfordAccumulator& acc) {
        ls.mean_us   = acc.mean();
        ls.stddev_us = acc.stddev();
        ls.min_us    = acc.min();
        ls.max_us    = acc.max();
    };
    // e2e: percentiles from reservoir, moments exact from Welford, jitter in arrival order
    auto reservoir_copy = reservoir_e2e_us_;
    r.e2e = stats::compute(reservoir_copy);
    fill(r.e2e, e2e_acc_);
    r.e2e.jitter_us = jitter_acc_.mean();
    r.transport     = r.e2e;  // transport == sent→received transit
    fill(r.serialization,   ser_acc_);
    fill(r.compression,     cmp_acc_);
    fill(r.decompression,   decomp_acc_);
    fill(r.deserialization, deser_acc_);

    return r;
}

}  // namespace pbt
