#pragma once
#include <cmath>
#include <cstdint>

namespace skeet::animation {
// Layer equality does not imply pose equality: eye/body yaw can change alone.
inline bool remote_animation_update_needed(bool manually_owned, bool layers_changed,
                                          std::int32_t ticks, float simulation_time,
                                          float last_update_time, bool eye_angles_changed = false) noexcept {
    return manually_owned && std::isfinite(simulation_time) &&
           (eye_angles_changed ||
            (simulation_time != last_update_time &&
             (layers_changed || ticks > 0 || simulation_time < last_update_time)));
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
