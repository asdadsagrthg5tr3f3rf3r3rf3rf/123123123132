#pragma once
#include "targeting.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>

namespace skeet::rage {
inline bool viable_hit(const TargetPoint& point, float threshold, int minimum_damage) noexcept {
    if (minimum_damage < 1 || point.damage < minimum_damage || point.hitbox < 0 || point.hitbox >= 19 ||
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
// Within one record even a perfect spread result cannot displace three
// earlier distinct safe points with the same or better descriptor rank.
struct PerfectPoints {
    std::array<RageVector, 3> positions{};
    unsigned count = 0, centers = 0;
    void observe(const TargetPoint& point, int minimum_damage) noexcept {
        if (!(point.flags & 1u) || !viable_hit(point, 1.f, minimum_damage)) return;
        for (unsigned i = 0; i < count; ++i)
            if (positions[i] == point.position) return;
        if (count < positions.size()) {
            positions[count++] = point.position;
            if (!(point.flags & 2u)) ++centers;
        }
    }
    bool full_for(unsigned flags) const noexcept {
        return count == positions.size() && ((flags & 2u) || centers == positions.size());
    }
};
// Keep up to three distinct, already evaluated points without re-aiming at an
// interpolated position. Equal scores retain descriptor order.
inline void select_hit_points(TargetCandidate& candidate, std::span<const TargetPoint> points,
                              float threshold, int minimum_damage) {
    std::array<const TargetPoint*, 3> chosen{};
    for (const auto& point : points) {
        if (!viable_hit(point, threshold, minimum_damage)) continue;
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

// Order cheap scan results first. Run the full validation only until one
// passes, keeping alternate points available if the first one fails.
struct RecordLimits {
    int tick;
    int minimum_damage;
};
template<class Limits, class Evaluate>
TargetCandidate* best_record_hit(TargetBatch& batch, Limits limits, Evaluate evaluate) {
    struct Trial {
        const TargetPoint* point;
        std::size_t slot;
        RecordLimits record;
    };
    std::array<Trial, 3 * std::tuple_size_v<decltype(batch.candidates)>> trials;
    std::size_t count = 0;
    for (std::size_t i = 0; i < batch.count; ++i) {
        const auto& candidate = *batch.candidates[i];
        const auto record = limits(candidate);
        const TargetPoint* points[]{&candidate.primary,
            (candidate.flags & 8U) ? &candidate.alternate_first : nullptr,
            (candidate.flags & 0x10U) ? &candidate.alternate_second : nullptr};
        for (const auto* point : points)
            if (point && viable_hit(*point, 0.f, record.minimum_damage))
                trials[count++] = {point, i, record};
    }
    std::sort(trials.begin(), trials.begin() + count, [](const Trial& a, const Trial& b) {
        if (prefer_hit(*a.point, a.record.tick, *b.point, b.record.tick)) return true;
        if (prefer_hit(*b.point, b.record.tick, *a.point, a.record.tick)) return false;
        if (a.slot != b.slot) return a.slot < b.slot;
        return a.point < b.point; // primary before alternates in the same candidate
    });
    for (std::size_t i = 0; i < count; ++i) {
        const auto& entry = trials[i];
        auto* candidate = batch.candidates[entry.slot];
        auto trial = *candidate;
        trial.primary = *entry.point;
        if (!evaluate(trial, *candidate, entry.record.minimum_damage) ||
            !viable_hit(trial.primary, 0.f, entry.record.minimum_damage)) continue;
        candidate->primary = trial.primary;
        candidate->flags &= ~0x18U;
        std::swap(batch.candidates[0], batch.candidates[entry.slot]);
        return candidate;
    }
    return nullptr;
}
}
