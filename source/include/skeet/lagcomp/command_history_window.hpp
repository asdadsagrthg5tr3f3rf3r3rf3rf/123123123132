#pragma once
// Rage history validation uses estimated command arrival, not shifted tickbase.
// Does not change globals, networking, exploit timing or stored record ticks.
#include "skeet/client/command_frame.hpp"
#include "skeet/lagcomp/history.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
namespace skeet::lagcomp {
struct CommandHistoryWindow {
    HistoryTickWindow ticks{1,0,1};
    bool adaptive = true, valid = false;
    int arrival_tick = 0, rewind_limit_ticks = 0, lerp_ticks = 0;
    int minimum_bt_ticks = -2, maximum_bt_ticks = 0, ping_spike_rewind_ticks = 0;
    float correction_seconds = 0;
    bool contains(int tick) const noexcept {
        return valid && tick >= ticks.first && tick <= ticks.last;
    }
    bool final_command_tick(int requested, int prepared, float correction, float interval,
                            std::int64_t command_cap, int& output) const noexcept {
        if (!accepts_pose(requested, prepared) || !std::isfinite(correction) || correction < 0 ||
            !std::isfinite(interval) || interval <= 0)
            return false;
        const double offset = std::floor(double(correction / interval + .5f));
        if (!std::isfinite(offset) || offset > std::numeric_limits<int>::max())
            return false;
        const auto final = std::int64_t(requested) + std::int64_t(offset);
        if (final < 0 || final > std::numeric_limits<int>::max() || final > command_cap)
            return false;
        output = int(final);
        return true;
    }
    bool accepts_source(int requested, int source, int newest) const noexcept {
        return contains(requested) && (requested > newest || requested == source);
    }
    bool accepts_pose(int requested, int prepared) const noexcept {
        return requested == prepared && contains(prepared);
    }
};
inline CommandHistoryWindow command_history_window(const client::CommandFrame& frame,
                                                     const HistoryTickTiming& source) noexcept {
    const auto timing = resolve_history_tick_timing(source);
    CommandHistoryWindow result;
    // HS has its own command-time rules. Keep its existing native window calculation.
    if (frame.field_1d4 == 2) {
        result.adaptive = false;
        result.ticks = calculate_history_tick_window(timing);
        result.valid = result.ticks.first <= result.ticks.last;
        return result;
    }
    if (!std::isfinite(timing.interval) || timing.interval <= 0 ||
        !std::isfinite(timing.latency_198) || timing.latency_198 < 0 ||
        !std::isfinite(timing.interpolation) || timing.interpolation < 0 ||
        timing.maximum_unlag_ms < 0) return result;
    const double interval = timing.interval;
    const double maximum = double(timing.maximum_unlag_ms) * .001;
    const double lerp = std::max(double(timing.latency_198), 0.0);
    const double correction = std::clamp(lerp + std::max(double(timing.interpolation), 0.0), 0.0, maximum);
    const auto arrival = std::int64_t(timing.tick_d4) + timing.tick_18c;
    const auto command_tick = std::int64_t(timing.command_tick);
    std::int32_t command_cap;
    std::memcpy(&command_cap, reinterpret_cast<const std::byte*>(&frame)+0x144, sizeof command_cap);

    // The requested BT display is command-relative: bt = command.tick -
    // requested_tick. Keep the lower edge at -2 and make the rewind edge
    // adaptive to the active PingSpike setting. At 64 tick with max-unlag
    // 200ms this yields [-2,12] at 0ms and [-2,15] at 50ms.
    const double base_ticks_value = std::floor(maximum / interval);
    const auto spike_ticks = std::max(timing.ping_spike_rewind_ticks, 0);
    constexpr auto min = std::numeric_limits<int>::min(), max = std::numeric_limits<int>::max();
    const double lerp_ticks = std::floor(double(timing.latency_198 / timing.interval + .5f));
    if (arrival <= 0 || arrival > max || command_tick < 0 || command_tick > max ||
        base_ticks_value > max || lerp_ticks > max)
        return result;
    const auto base_ticks = std::int64_t(base_ticks_value);
    const auto maximum_bt = base_ticks + spike_ticks;
    if (maximum_bt < 0 || maximum_bt > max)
        return result;
    const auto first = command_tick - maximum_bt;
    const auto requested_last = command_tick + 2; // bt == -2
    const auto command_limit = std::int64_t(command_cap) + timing.tick_18c -
                               std::int64_t(lerp_ticks);
    const auto last = std::min({arrival, requested_last, command_limit});
    if (first < min || first > max || last < min || last > max || first > last)
        return result;
    result.arrival_tick = int(arrival);
    result.rewind_limit_ticks = int(maximum_bt);
    result.minimum_bt_ticks = int(command_tick - last);
    result.maximum_bt_ticks = int(command_tick - first);
    result.ping_spike_rewind_ticks = spike_ticks;
    result.lerp_ticks = int(lerp_ticks);
    result.correction_seconds = float(correction);
    result.ticks = {int(first), int(last), int(first)};
    result.valid = true;
    return result;
}
} // namespace skeet::lagcomp
