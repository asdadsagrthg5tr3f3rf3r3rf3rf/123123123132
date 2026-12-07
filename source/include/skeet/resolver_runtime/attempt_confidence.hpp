#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace skeet::resolver_runtime {
// Source-only per-player memory. Scores are evidence, never permanent locks.
struct AttemptConfidence {
    struct Outcomes { unsigned hits = 0, misses = 0; };
    std::array<std::array<Outcomes, 3>, 4> outcomes{};
    std::array<std::array<float, 3>, 4> scores{};
    std::uint64_t generation = 0;
    std::int32_t tick = 0;
    unsigned motion = 0;
    bool active = false;
    static unsigned motion_class(float x, float y, std::uint32_t flags) noexcept {
        if (!std::isfinite(x) || !std::isfinite(y)) return 3;
        if (!(flags & 1u)) return 2;
        return x * x + y * y > 400.0f ? 1 : 0;
    }
    void observe(std::uint64_t next_generation, std::int32_t next_tick,
                 unsigned next_motion, float interval) noexcept {
        if (!std::isfinite(interval) || interval <= 0) return;
        if (!active || generation != next_generation) {
            scores = {};
            outcomes = {};
            generation = next_generation;
            tick = next_tick;
            motion = next_motion;
            active = true;
            return;
        }
        if (next_tick <= tick) return;
        // Four-second half-life, plus an immediate discount on movement changes.
        const auto elapsed = double(std::int64_t(next_tick) - tick) * interval;
        const float decay = float(std::exp2(-elapsed / 4.0)) *
            (motion == next_motion ? 1.0f : 0.25f);
        for (auto& mode : scores)
            for (auto& score : mode) score *= decay;
        tick = next_tick;
        motion = next_motion;
    }
    void feedback(unsigned mode, unsigned attempt, unsigned shot_motion, bool hit) noexcept {
        if (!active || mode >= scores.size()) return;
        auto& counts = outcomes[mode][attempt % 3];
        ++(hit ? counts.hits : counts.misses);
        if (shot_motion != motion) return;
        auto& score = scores[mode][attempt % 3];
        score = std::clamp(score + (hit ? 1.0f : -2.0f), -4.0f, 4.0f);
    }
    float score(unsigned mode, unsigned attempt) const noexcept {
        return active && mode < scores.size() ? scores[mode][attempt % 3] : 0.f;
    }
    std::uint8_t prefer(unsigned mode, std::uint8_t previous, std::uint8_t fallback,
                        unsigned allowed) const noexcept {
        if (!active || mode == 0 || mode >= 3) return fallback;
        unsigned selected = fallback % 3;
        float best = scores[mode][selected];
        for (unsigned candidate = 0; candidate < 3; ++candidate)
            if (candidate != previous % 3 && (allowed & (1u << candidate)) &&
                scores[mode][candidate] > best + 0.25f) {
                selected = candidate;
                best = scores[mode][candidate];
            }
        if (selected == fallback % 3) return fallback;
        for (unsigned delta = 1; delta <= 3; ++delta) {
            const auto next = std::uint8_t(previous + delta);
            if (next % 3 == selected) return next;
        }
        return fallback;
    }
};
}
