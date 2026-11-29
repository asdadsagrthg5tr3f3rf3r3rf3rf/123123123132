#pragma once
#include <cmath>
#include <cstdint>

namespace skeet::animation {
// Layer equality does not imply pose equality: eye/body yaw can change alone.
// The animation clock prevents replaying an already consumed simulation tick.
inline bool remote_animation_update_needed(bool manually_owned, bool layers_changed,
                                          std::int32_t ticks, float simulation_time,
                                          float last_update_time) noexcept {
    // A layer change must not bypass the simulation clock. Replaying the same
    // tick advances feet yaw again because the update repairs dt to one interval.
    return manually_owned && std::isfinite(simulation_time) &&
           simulation_time != last_update_time && (layers_changed || ticks > 0);
}
// Re-entering an animation update at the same time must have a positive dt.
// A future timestamp (including one left over after a time reset) also needs repair.
inline float remote_animation_previous_time(float previous, float now, float interval) noexcept {
    if (std::isfinite(now) && std::isfinite(interval) && interval > 0.0f &&
        (!std::isfinite(previous) || previous >= now))
        return now - interval;
    return previous;
}
} // namespace skeet::animation
