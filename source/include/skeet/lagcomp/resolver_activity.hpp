#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace skeet::lagcomp {
// Per player, advanced only by fresh network observations, never render frames.
struct ResolverActivity {
    enum class Mode {
        unknown,
        bot,
        observing,
        active
    };
    Mode mode = Mode::unknown;
    float hold = 0, yaw_time = 0, pitch_time = 0;
    unsigned gaps = 0;
    bool bypass() const noexcept {
        return mode == Mode::bot || mode == Mode::observing;
    }
    bool active() const noexcept {
        return mode == Mode::active;
    }

    void update(bool bot, bool enabled, bool fresh, bool discontinuity, bool jitter, int ticks,
                float interval, float delta, float pitch) noexcept {
        if (bot || !enabled) {
            *this = {};
            mode = bot ? Mode::bot : Mode::observing;
            return;
        }
        if (mode == Mode::unknown || mode == Mode::bot)
            mode = Mode::observing;
        if (fresh && interval > 0 && std::isfinite(interval)) {
            const float dt = std::min(.125f, interval * std::clamp(ticks, 1, 16));
            hold = std::max(0.f, hold - dt);
            gaps = ((gaps << 1) | unsigned(ticks > 1)) & 15u;
            // A single short gap is consistent with network loss. A longer burst
            // or two grouped updates in the last four samples also covers fakelag.
            const bool lag = ticks >= 3 || (gaps & (gaps - 1u)) != 0;
            const float turn = std::abs(std::remainder(delta, 360.f));
            yaw_time = turn > 40.f ? yaw_time + dt : 0.f;
            pitch_time = std::abs(pitch) > 70.f ? pitch_time + dt : 0.f;
            if (jitter || lag || yaw_time >= .25f || (pitch_time >= .25f && yaw_time >= .06f))
                hold = 1.f;
        }
        // A rollback can have zero new simulation ticks. Keep this independent
        // of both the angle classifier and the fresh-sample path.
        if (discontinuity)
            hold = 1.f;
        mode = hold > 0 ? Mode::active : Mode::observing;
    }
};
}
