#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace skeet::lagcomp {
struct HistoryClocks {
    std::int32_t server_tick;
    float real_time;
};
inline const char* history_clock_rollback(HistoryClocks previous, HistoryClocks current) noexcept {
    if (current.server_tick < previous.server_tick)
        return current.real_time < previous.real_time ? "both_clocks_rollback" : "server_tick_rollback";
    return current.real_time < previous.real_time ? "real_time_rollback" : nullptr;
}

struct HistoryResetContext {
    std::optional<HistoryClocks> previous;
    std::optional<HistoryClocks> current;
    std::optional<std::int32_t> receive_tick;
    std::optional<std::int32_t> simulation_tick;
};

struct HistoryResetEvent {
    const char* reason = nullptr;
    std::uint64_t before = 0, after = 0;
    std::int32_t previous_receive = 0, previous_simulation = 0;
    HistoryResetContext context{};
};

// Keep the transition that ended a pending shot's segment, even across reactivation.
// An evicted event must not be replaced with a more recent, unrelated reset.
class HistoryResetTrace {
    std::array<HistoryResetEvent, 8> events_{};
    std::size_t next_ = 0;
public:
    void record(const HistoryResetEvent& event) noexcept {
        if (event.before == event.after) return;
        events_[next_] = event;
        next_ = (next_ + 1) % events_.size();
    }
    const HistoryResetEvent* find(std::uint64_t generation) const noexcept {
        for (const auto& event : events_)
            if (event.reason && event.before == generation) return &event;
        return nullptr;
    }
};
}
