#pragma once
#include "skeet/client/command_frame.hpp"
#include "skeet/client/player_state.hpp"
#include "skeet/resolver_runtime/build_validation.hpp"
#include "skeet/lagcomp/history_profile.hpp"
#include "skeet/rage/record_plan.hpp"
#include "skeet/resolver_runtime/attempts.hpp"
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace skeet::rage {
inline bool use_hit_priority(const client::CommandFrame& frame) noexcept {
    // Preserve the existing distance-only branch for the two special cases.
    return frame.weapon_kind_124 != 0 && frame.weapon_id_d8 != 31;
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

inline bool published_stamp(const client::PlayerState& player, std::uint32_t age,
                           const lagcomp::LagRecord& record) noexcept {
    const auto& ring = player.history;
    const auto& live = player.history_continuity;
    if (!live.active || ring.find(age) != &record) return false;
    const auto& pose = player.recorded_poses[(ring.first + age) & 31U];
    const auto& h = record.header;
    return pose.published && pose.generation == live.generation &&
           pose.simulation_tick == h.simulation_tick && pose.receive_tick == h.receive_tick &&
           (!player.correction_required || pose.corrected) &&
           (!player.resolver_activity.bypass() || player.correction_required || !pose.corrected);
}

inline bool published_pose(const client::PlayerState& player, std::uint32_t age,
                           const lagcomp::LagRecord& record) noexcept {
    return published_stamp(player, age, record) && usable_pose(record);
}

// Preserve the whole continuous segment. Reading the stamp is cheap. Only the
// poses actually reached by the scheduler need the full matrix walk.
inline RecordPlan plan_records(const client::PlayerState& player, int first, int last) noexcept {
    lagcomp::HistoryProfileScope profile(lagcomp::HistoryStage::record_selection);
    RecordPlan plan;
    const auto& ring = player.history;
    const auto& live = player.history_continuity;
    if (first > last || !live.active || live.replaying || ring.count > ring.records.size() ||
        !std::isfinite(live.interval) || live.interval <= 0) return plan;
    lagcomp::HistoryCursor cursor(live);
    const lagcomp::LagRecordHeader* newer = nullptr;
    for (unsigned age = 0; age < ring.count; ++age) {
        const auto* record = ring.find(age);
        if (!record || record->header.simulation_tick < first || !cursor.advance(record->header))
            break;
        const auto& h = record->header;
        if (h.simulation_tick > last) continue;
        if (!plan.in_window++) plan.newest = h.simulation_tick;
        plan.oldest = h.simulation_tick;
        if (!published_stamp(player, age, *record)) continue;
        const auto bit = 1U << age;
        if (!plan.remaining) plan.first_tick = h.simulation_tick;
        plan.last_tick = h.simulation_tick;
        plan.remaining |= bit;
        if (newer && (newer->player_flags != h.player_flags ||
                      newer->duck_amount != h.duck_amount ||
                      newer->resolver_mode != h.resolver_mode ||
                      ((newer->flags ^ h.flags) & 0xA0u) ||
                      newer->origin != h.origin || newer->animation_yaw != h.animation_yaw))
            plan.transitions |= bit;
        newer = &h;
    }
    return plan;
}

// Materialized view for callers that require the complete validated tick list.
inline std::vector<std::int32_t> reliable_ticks(const client::PlayerState& player,
                                                std::int32_t first, std::int32_t last) {
    auto plan = plan_records(player, first, last);
    std::vector<std::int32_t> ticks;
    ticks.reserve(std::popcount(plan.remaining));
    while (plan.remaining) {
        const auto age = unsigned(std::countr_zero(plan.remaining));
        plan.remaining &= plan.remaining - 1;
        const auto& r = player.history.at(age);
        if (usable_pose(r)) ticks.push_back(r.header.simulation_tick);
    }
    return ticks;
}

inline bool matches_projected_pose(const client::PlayerState& player,
                                   const lagcomp::LagRecord* source,
                                   const lagcomp::LagRecord& prepared, int requested,
                                   int source_tick, int received, int steps) noexcept {
    if (!source || player.history_continuity.replaying || player.history.find(0) != source ||
        steps <= 0 || std::int64_t(source_tick) + steps != requested ||
        prepared.header.simulation_tick != requested || prepared.header.receive_tick != received ||
        source->header.simulation_tick != source_tick || source->header.receive_tick != received ||
        (source->header.flags & 0x200U) ||
        ((source->header.flags ^ prepared.header.flags) & 0x80U)) return false;
    return published_pose(player, 0, *source) && usable_pose(prepared);
}

// A flagged resolver advance is evaluated on the private copy only.
// Reproduce it from the current source for comparison without changing the ring.
inline bool same_pose_inputs(const lagcomp::LagRecord& source, const lagcomp::LagRecord& prepared,
                             int requested) noexcept {
    const auto& a = source.header;
    const auto& b = prepared.header;
    return a.simulation_tick == requested && b.simulation_tick == requested &&
           a.receive_tick == b.receive_tick && a.origin == b.origin &&
           a.animation_yaw == b.animation_yaw && a.eye_pitch == b.eye_pitch &&
           a.resolver_index == b.resolver_index && a.resolver_mode == b.resolver_mode &&
           a.resolver_state == b.resolver_state && ((a.flags ^ b.flags) & 0xC0U) == 0 &&
           std::memcmp(&source.animation, &prepared.animation, sizeof(prepared.animation)) == 0;
}
inline bool prepared_from_source(const lagcomp::LagRecord& source, const lagcomp::LagRecord& prepared,
                                 int requested, bool advanced) noexcept {
    if (!advanced) return same_pose_inputs(source, prepared, requested);
    if ((source.header.flags & 0xC0U) != 0xC0U) return false;
    auto copy = source;
    resolver_runtime::advance_flagged_resolver_attempt(copy, 4U);
    return same_pose_inputs(copy, prepared, requested);
}
inline bool matches_recorded_pose(const client::PlayerState& player,
                                  const lagcomp::LagRecord* source,
                                  const lagcomp::LagRecord& prepared, int requested,
                                  bool* corrected = nullptr, bool advanced = false) noexcept {
    const auto& ring = player.history;
    if (!source || player.history_continuity.replaying || ring.count > ring.records.size() ||
        prepared.header.simulation_tick != requested || !usable_pose(prepared)) return false;
    for (std::uint32_t age = 0; age < ring.count; ++age) {
        const auto* current = ring.find(age);
        if (!current) return false;
        if (current != source) continue;
        if (!published_pose(player, age, *current)) return false;
        if (corrected) *corrected = player.recorded_poses[(ring.first + age) & 31U].corrected;
        return prepared_from_source(*current, prepared, requested, advanced);
    }
    return false;
}
}
