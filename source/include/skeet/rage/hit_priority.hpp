#pragma once
#include "targeting.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>

namespace skeet::rage {
inline bool viable_hit(const TargetPoint& point, float threshold) noexcept {
    if (point.damage <= 0 || point.hitbox < 0 || point.hitbox >= 19 ||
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
    void observe(const TargetPoint& point) noexcept {
        if (!(point.flags & 1u) || !viable_hit(point, 1.f)) return;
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

// Called only after primary and both alternates have failed. Every remaining
// distinct position still goes through the full final checks. The scratch
// range belongs to this target and will be cleared on its next record.
template<class Evaluate>
bool try_reserve_points(TargetCandidate& candidate, std::span<TargetPoint> points,
                        float threshold, Evaluate evaluate) {
    const auto submitted = [&](const TargetPoint& point) {
        return !viable_hit(point, threshold) || point.position == candidate.primary.position ||
            ((candidate.flags & 8U) && point.position == candidate.alternate_first.position) ||
            ((candidate.flags & 0x10U) && point.position == candidate.alternate_second.position);
    };
    auto end = std::remove_if(points.begin(), points.end(), submitted);
    while (points.begin() != end) {
        auto best = std::min_element(points.begin(), end, [](const auto& a, const auto& b) {
            return prefer_hit(a, 0, b, 0);
        });
        auto trial = candidate;
        trial.primary = *best;
        if (evaluate(trial, candidate) && viable_hit(trial.primary, 0.f)) {
            candidate.primary = trial.primary;
            candidate.flags &= ~0x18U;
            return true;
        }
        const auto position = best->position;
        end = std::remove_if(points.begin(), end, [&](const TargetPoint& other) {
            return other.position == position;
        });
    }
    return false;
}

// Order cheap scan results first. Run the full validation only until one
// passes, keeping alternate points available if the first one fails.
template<class Tick, class Evaluate>
TargetCandidate* best_record_hit(TargetBatch& batch, Tick tick, Evaluate evaluate) {
    struct Trial {
        const TargetPoint* point;
        std::size_t slot;
        int tick;
    };
    std::array<Trial, 3 * std::tuple_size_v<decltype(batch.candidates)>> trials;
    std::size_t count = 0;
    for (std::size_t i = 0; i < batch.count; ++i) {
        const auto& candidate = *batch.candidates[i];
        const int requested = tick(candidate);
        const TargetPoint* points[]{&candidate.primary,
            (candidate.flags & 8U) ? &candidate.alternate_first : nullptr,
            (candidate.flags & 0x10U) ? &candidate.alternate_second : nullptr};
        for (const auto* point : points)
            if (point && viable_hit(*point, 0.f))
                trials[count++] = {point, i, requested};
    }
    std::sort(trials.begin(), trials.begin() + count, [](const Trial& a, const Trial& b) {
        if (prefer_hit(*a.point, a.tick, *b.point, b.tick)) return true;
        if (prefer_hit(*b.point, b.tick, *a.point, a.tick)) return false;
        if (a.slot != b.slot) return a.slot < b.slot;
        return a.point < b.point; // primary before alternates in the same candidate
    });
    for (std::size_t i = 0; i < count; ++i) {
        const auto& entry = trials[i];
        auto* candidate = batch.candidates[entry.slot];
        auto trial = *candidate;
        trial.primary = *entry.point;
        if (!evaluate(trial, *candidate) ||
            !viable_hit(trial.primary, 0.f)) continue;
        candidate->primary = trial.primary;
        candidate->flags &= ~0x18U;
        std::swap(batch.candidates[0], batch.candidates[entry.slot]);
        return candidate;
    }
    return nullptr;
}
}
