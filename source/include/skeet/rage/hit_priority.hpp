#pragma once
#include "targeting.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>

namespace skeet::rage {
inline bool viable_hit(const TargetPoint& point, float threshold) noexcept {
    if (point.damage < 1 || point.hitbox < 0 || point.hitbox >= 19 ||
        !std::isfinite(point.chance) || point.chance <= 0 || point.chance > 1 ||
        !(point.chance >= threshold)) return false;
    for (float axis : point.position)
        if (!std::isfinite(axis)) return false;
    return true;
}
inline bool prefer_hit(const TargetPoint& a, int a_tick, const TargetPoint& b, int b_tick) noexcept {
    if ((a.flags ^ b.flags) & 1U) return (a.flags & 1U) != 0;
    if (a.chance != b.chance) return a.chance > b.chance;
    if (a_tick != b_tick) return a_tick > b_tick;
    return (a.flags & 2U) < (b.flags & 2U);
}
// Keep up to three distinct, already evaluated points without re-aiming at an
// interpolated position. Equal scores retain descriptor order.
inline void select_hit_points(TargetCandidate& candidate, std::span<const TargetPoint> points,
                              float threshold) {
    std::array<const TargetPoint*, 3> chosen{};
    for (const auto& point : points) {
        if (!viable_hit(point, threshold)) continue;
        auto at = chosen.begin();
        for (; at != chosen.end() && *at; ++at)
            if (prefer_hit(point, 0, **at, 0)) break;
        if (at == chosen.end()) continue;
        auto duplicate = std::find_if(chosen.begin(), chosen.end(), [&](const TargetPoint* value) {
            return value && value->position == point.position;
        });
        if (duplicate < at) continue;
        const auto last = duplicate == chosen.end() ? chosen.end() - 1 : duplicate;
        std::move_backward(at, last, last + 1);
        *at = &point;
    }
    candidate.flags &= ~0x18U;
    if (!chosen[0]) { candidate.primary = {}; return; }
    candidate.primary = *chosen[0];
    if (chosen[1]) { candidate.alternate_first = *chosen[1]; candidate.flags |= 8U; }
    if (chosen[2]) { candidate.alternate_second = *chosen[2]; candidate.flags |= 0x10U; }
}

// Final evaluation may reject the provisional winner or change its chance.
// Only mutate the winning candidate after every comparison has finished.
template<class Evaluate>
TargetCandidate* best_record_hit(TargetBatch& batch, Evaluate evaluate) {
    TargetCandidate* winner = nullptr;
    TargetPoint best{};
    int best_tick = 0;
    for (std::size_t i = 0; i < batch.count; ++i) {
        auto& candidate = *batch.candidates[i];
        const TargetPoint* points[]{&candidate.primary,
            (candidate.flags & 8U) ? &candidate.alternate_first : nullptr,
            (candidate.flags & 0x10U) ? &candidate.alternate_second : nullptr};
        for (const auto* point : points) {
            if (!point || !viable_hit(*point, 0.f)) continue;
            auto trial = candidate;
            trial.primary = *point;
            int tick = 0;
            if (!evaluate(trial, candidate, tick) || !viable_hit(trial.primary, 0.f)) continue;
            if (!winner || prefer_hit(trial.primary, tick, best, best_tick)) {
                winner = &candidate;
                best = trial.primary;
                best_tick = tick;
            }
        }
    }
    if (winner) {
        winner->primary = best;
        winner->flags &= ~0x18U;
        for (std::size_t i = 0; i < batch.count; ++i)
            if (batch.candidates[i] == winner) {
                std::swap(batch.candidates[0], batch.candidates[i]);
                break;
            }
    }
    return winner;
}
}
