#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <mutex>

namespace skeet::lagcomp {
// Keep the original public stage numbers stable.
enum class HistoryStage : unsigned {
    capture, matrices, lookup, wait, record_selection, scan, final_chance, esp_flags, esp_text, prepare_record, extrapolate, record_search, count
};
struct HistoryProfileSample {
    std::uint64_t total = 0;
    std::size_t retained = 0;
    double p50_us = 0, p95_us = 0, p99_us = 0, maximum_us = 0;
};
class HistoryProfiler {
    struct Bucket {
        std::mutex mutex;
        std::array<double, 512> values{};
        std::uint64_t total = 0;
    };
    std::array<Bucket, unsigned(HistoryStage::count)> buckets_;
public:
    std::atomic<bool> enabled{false};
    void add(HistoryStage stage, double microseconds) {
        auto& bucket = buckets_[unsigned(stage)];
        std::lock_guard lock(bucket.mutex);
        bucket.values[bucket.total++ % bucket.values.size()] = microseconds;
    }
    void reset() {
        for (auto& bucket : buckets_) {
            std::lock_guard lock(bucket.mutex);
            bucket.total = 0;
        }
    }
    HistoryProfileSample snapshot(HistoryStage stage) {
        std::array<double, 512> values;
        HistoryProfileSample out;
        {
            auto& bucket = buckets_[unsigned(stage)];
            std::lock_guard lock(bucket.mutex);
            out.total = bucket.total;
            out.retained = std::min<std::uint64_t>(out.total, values.size());
            std::copy_n(bucket.values.begin(), out.retained, values.begin());
        }
        if (!out.retained)
            return out;
        std::sort(values.begin(), values.begin() + out.retained);
        auto percentile = [&](std::size_t percent) {
            return values[(out.retained * percent + 99) / 100 - 1];
        };
        out.p50_us = percentile(50);
        out.p95_us = percentile(95);
        out.p99_us = percentile(99);
        out.maximum_us = values[out.retained - 1];
        return out;
    }
};
inline HistoryProfiler history_profiler;
class HistoryProfileScope {
    using Clock = std::chrono::steady_clock;
    HistoryStage stage_;
    bool enabled_;
    Clock::time_point start_;
public:
    explicit HistoryProfileScope(HistoryStage stage, bool active = true) noexcept
        : stage_(stage), enabled_(active && history_profiler.enabled.load(std::memory_order_relaxed)) {
        if (enabled_)
            start_ = Clock::now();
    }
    ~HistoryProfileScope() {
        if (enabled_) {
            const auto elapsed = std::chrono::duration<double, std::micro>(Clock::now() - start_).count();
            try { history_profiler.add(stage_, elapsed); } catch (...) {}
        }
    }
};
}
