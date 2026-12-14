#pragma once
#include "skeet/client/command_frame.hpp"
#include "skeet/client/player_state.hpp"
#include "skeet/resolver_runtime/build_validation.hpp"
#include "skeet/lagcomp/history_profile.hpp"
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <vector>

namespace skeet::rage {
inline bool use_hit_priority(const client::CommandFrame& frame) noexcept {
    // Preserve the existing distance-only branch for the two special cases.
    return frame.weapon_kind_124 != 0 && frame.weapon_id_d8 != 31;
}

// Only Auto (0) and HP+N (>100) need the dynamic menu calculation.
// A literal slider value must survive low health and prediction adjustments.
inline constexpr int fixed_record_damage(bool override_active, int raw) noexcept {
    if (!override_active) return 100;
    return raw >= 1 && raw <= 100 ? raw : 0;
}

inline bool usable_pose(const lagcomp::LagRecord& record) noexcept {
    const auto& h = record.header;
    const auto& a = record.animation;
    if (!(h.flags & 4U) || !std::isfinite(h.animation_yaw) || !std::isfinite(h.eye_pitch) ||
        !std::isfinite(h.duck_amount) || a.layer_count < 1 ||
        a.layer_count > static_cast<int>(a.layers.size()) ||
        !resolver_runtime::complete_hitbox_matrices(19, record.matrices))
        return false;
    for (const auto& values : {h.origin, h.velocity})
        for (const auto value : values)
            if (!std::isfinite(value)) return false;
    for (float parameter : a.pose_parameters)
        if (!std::isfinite(parameter)) return false;
    if (h.flags & 0x80U)
        for (const auto& alternate : record.alternatives)
            if (!resolver_runtime::complete_hitbox_matrices(19, alternate.matrices)) return false;
    return true;
}

inline bool published_pose(const client::PlayerState& player, std::uint32_t age,
                           const lagcomp::LagRecord& record) noexcept {
    const auto& ring = player.history;
    const auto& live = player.history_continuity;
    if (!live.active || ring.find(age) != &record) return false;
    const auto& pose = player.recorded_poses[(ring.first + age) & 31U];
    const auto& h = record.header;
    return pose.published && pose.generation == live.generation &&
           pose.simulation_tick == h.simulation_tick && pose.receive_tick == h.receive_tick &&
           (!player.correction_required || pose.corrected) &&
           (!player.resolver_activity.bypass() || player.correction_required || !pose.corrected) &&
           usable_pose(record);
}

// The ring is newest first. Pick a real interior sample closest to the time midpoint.
// Duplicates and discontinuities cannot extend the current segment.
inline std::vector<std::int32_t> reliable_ticks(const client::PlayerState& player,
                                                std::int32_t first, std::int32_t last) {
    lagcomp::HistoryProfileScope profile(lagcomp::HistoryStage::record_selection);
    const auto& ring = player.history;
    const auto& live = player.history_continuity;
    if (first > last || !live.active || live.replaying || ring.count > ring.records.size()) return {};
    if (!std::isfinite(live.interval) || live.interval <= 0) return {};
    lagcomp::HistoryCursor cursor(live);
    // Check continuity through the entire window, but only touch the matrices
    // of records still in contention. Never cache results across publications.
    std::uint32_t begin = 0, end = 0;
    for (; end < ring.count; ++end) {
        const auto* record = ring.find(end);
        if (!record || record->header.simulation_tick < first || !cursor.advance(record->header))
            break;
        if (record->header.simulation_tick > last) begin = end + 1;
    }
    const auto valid = [&](std::uint32_t age) {
        return published_pose(player, age, *ring.find(age));
    };
    const auto tick = [&](std::uint32_t age) { return ring.find(age)->header.simulation_tick; };
    while (begin < end && !valid(begin)) ++begin;
    if (begin == end) return {};
    const int newest = tick(begin);
    while (begin + 1 < end && !valid(end - 1)) --end;
    if (begin + 1 == end) return {newest};
    const int oldest = tick(end - 1);
    const auto sum = std::int64_t(newest) + oldest;
    // Merge the two sides of the midpoint by distance. On a tie pick the
    // fresher record, and continue outwards if its animation is invalid.
    auto right = begin + 1;
    while (right < end - 1 && 2LL * tick(right) > sum) ++right;
    auto left = right - 1;
    while (left > begin || right < end - 1) {
        const bool newer = right == end - 1 ||
            (left > begin && 2LL * tick(left) - sum <= sum - 2LL * tick(right));
        const auto age = newer ? left-- : right++;
        if (valid(age)) return {newest, tick(age), oldest};
    }
    return {newest, oldest};
}

// Attachment refresh can change prepared matrices. Compare animation inputs and
// resolver identity against the still-owned source, validating both matrix sets.
inline bool matches_recorded_pose(const client::PlayerState& player,
                                  const lagcomp::LagRecord* source,
                                  const lagcomp::LagRecord& prepared, int requested,
                                  bool* corrected = nullptr) noexcept {
    const auto& ring = player.history;
    if (!source || player.history_continuity.replaying || ring.count > ring.records.size() ||
        prepared.header.simulation_tick != requested || !usable_pose(prepared)) return false;
    for (std::uint32_t age = 0; age < ring.count; ++age) {
        const auto* current = ring.find(age);
        if (!current) return false;
        if (current != source) continue;
        const auto& a = current->header;
        const auto& b = prepared.header;
        if (!published_pose(player, age, *current)) return false;
        if (corrected) *corrected = player.recorded_poses[(ring.first + age) & 31U].corrected;
        return a.simulation_tick == requested &&
               a.receive_tick == b.receive_tick && a.origin == b.origin &&
               a.animation_yaw == b.animation_yaw && a.eye_pitch == b.eye_pitch &&
               a.resolver_index == b.resolver_index && a.resolver_mode == b.resolver_mode &&
               a.resolver_state == b.resolver_state && ((a.flags ^ b.flags) & 0x80U) == 0 &&
               std::memcmp(&current->animation, &prepared.animation, sizeof(prepared.animation)) == 0;
    }
    return false;
}
}
