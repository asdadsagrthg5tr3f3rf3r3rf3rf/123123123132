#pragma once
// Source-owned diagnostics only: no native record/layout or gameplay writes.
#include "skeet/config.hpp"
#include "record_plan.hpp"
#include "skeet/lagcomp/backtrack_range_audit.hpp"
#include "skeet/lagcomp/history_reset_trace.hpp"
#include "skeet/misc/logs.hpp"
#include <array>
#include <bit>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>
#include <memory>
#include <optional>

namespace skeet::rage {
inline const char* shot_log_hitgroup(int group) noexcept {
    constexpr const char* names[]{"body", "head", "chest", "stomach", "left arm",
                                 "right arm", "left leg", "right leg", "neck"};
    return group >= 0 && group < 9 ? names[group] : "unknown";
}
inline std::string shot_log_integer(std::int64_t value) {
    return std::to_string(value);
}
inline std::string shot_log_real(double value, const char* suffix = "") {
    if (!std::isfinite(value)) return "n/a";
    char text[96];
    std::snprintf(text, sizeof text, "%.1f%s", value, suffix);
    return text;
}
inline std::string shot_log_name(std::string_view input) {
    std::string result(input.substr(0, 127));
    for (char& c : result)
        if (static_cast<unsigned char>(c) < 32 || c == 127) c = ' ';
    return result.empty() ? "unknown" : result;
}
inline constexpr float shot_origin_mismatch_threshold = 0.5f;
struct ShotOriginLog {
    std::optional<double> saved_to_packet;
    std::optional<double> packet_to_impact;
    bool packet_origin_used = false;
    bool unmatched_packet = false;
};
enum class MissDiagStage : std::uint8_t {
    none = 0,
    timeout_no_fire,
    hit_different_player,
    multi_hurt_batch,
    unisolated_hurt_batch,
    death_before_impact,
    classified_ray,
};
struct MissDiagnostics {
    MissDiagStage stage = MissDiagStage::none;
    bool has_origin_and_dir = false;
    bool confirmed_impact = false;
    bool ray_tests_disabled = false;
    bool has_hitboxes = false;
    bool ray_intersected_hitbox = false;
    bool clear_path = false;
    bool penetrated_path = false;
    bool record_ready = false;
    bool record_expired = false;
    unsigned raw_shot_flags = 0;
    bool has_log_snapshot = false;
    bool log_fire_confirmed = false;
    bool unique_fire = false;
    bool batch_isolated = false;
    bool has_fire_packet = false;
    bool matched_packet = false;
    bool target_died_same_tick = false;
    bool any_hurt_in_batch = false;
    bool valid_impacts = false;
    bool packet_origin_used = false;
    bool direction_matches_packet = false;
    float direction_delta_deg = -1.0f;
    float origin_shift_units = -1.0f;
    const char* guard_rejection = nullptr;
    const char* guard_history_only = nullptr;
    std::int32_t actual_hurt_victim = -1;
    // Correction sub-classification context captured from the evaluated shot
    // record, shot-time snapshot, and read-only alternative pose ray tests.
    bool has_correction_context = false;
    std::uint32_t record_flags = 0;
    std::uint32_t eval_flags = 0;
    std::uint32_t target_player_flags = 0;
    float target_duck_amount = 0.0f;
    float target_eye_pitch = 0.0f;
    std::uint8_t resolver_index = 0;
    std::uint8_t resolver_state = 0;
    std::uint8_t resolver_attempt = 0;
    std::uint8_t shot_phase = 0;
    bool force_body_yaw = false;
    bool target_any_jitter = false;
    bool target_two_way_jitter = false;
    bool defensive_tickbase = false;
    bool defensive_breaking_lc = false;
    bool defensive_fake_update = false;
    bool all_variants_intersected = false;
    unsigned other_variants_valid = 0;
    unsigned other_variants_missed = 0;
};
inline ShotOriginLog measure_shot_origins(const std::array<float, 3>& saved,
                                          const std::array<float, 3>* packet,
                                          const std::array<float, 3>* impact_origin,
                                          bool packet_origin_used, bool unmatched_packet) noexcept {
    ShotOriginLog result;
    result.unmatched_packet = unmatched_packet;
    if (!packet || unmatched_packet)
        return result;
    const auto distance = [](const auto& a, const auto& b) -> std::optional<double> {
        for (std::size_t axis = 0; axis != 3; ++axis)
            if (!std::isfinite(a[axis]) || !std::isfinite(b[axis]))
                return std::nullopt;
        return std::hypot(double(a[0]) - b[0], double(a[1]) - b[1], double(a[2]) - b[2]);
    };
    result.saved_to_packet = distance(saved, *packet);
    if (!result.saved_to_packet)
        return result;
    result.packet_origin_used = packet_origin_used;
    if (impact_origin)
        result.packet_to_impact = distance(*packet, *impact_origin);
    return result;
}
struct AnimationLogEvidence;
struct ShotLogSnapshot {
    bool valid = false, fired = false, resolved = false, hit_logged = false;
    int command = 0, id = 0, target = 0, expected_hitgroup = -1, expected_damage = -1;
    int last_known_health = -1, requested_tick = 0, pose_tick = 0, client_tick = 0;
    std::uint32_t weapon = 0, hurt_weapon = 0;
    bool timing_known = false, record_known = false, delay_known = false;
    int sent_tick = 0;
    int target_armor = -1, target_helmet = -1;
    std::array<float, 3> shot_origin{}, aim_point{};
    float desync = 0;
    double delay_ms = 0, published_at = 0;
    bool search_known = false;
    double search_ms = 0, search_span_ms = 0;
    PointFailures point_failures{};
    bool reserve_point = false;
    int no_point_commands = 0, rejected_commands = 0;
    std::uint64_t publication_order = 0;
    std::string name;
    int extrapolation_ticks = 0, anchor_tick = 0, anchor_receive_tick = 0;
    std::array<float, 3> extrapolated_origin{}, anchor_origin{};
    bool anchor_known = false, position_error_known = false, extrapolation_error = false;
    float position_error = 0;
    ShotOriginLog origin_log{};
    MissDiagnostics miss_diag{};
    std::shared_ptr<const AnimationLogEvidence> animation_evidence;
    bool animation_desync = false;
    lagcomp::BacktrackRangeAudit backtrack_audit{};
    bool shot_context_captured = false;
    bool target_any_jitter = false;
    bool target_two_way_jitter = false;
    bool defensive_tickbase = false;
    bool defensive_breaking_lc = false;
    bool defensive_fake_update = false;
    std::uint8_t shot_phase = 0;

};
// Delay is continuous final-candidate availability -> local shot commit.
// It is NOT RTT, feedback latency, or a claim about time spent in one gate.
struct ShotLogDelay {
    int command = 0, target = 0, health = 0;
    std::uint32_t weapon = 0;
    const void* identity = nullptr;
    double began = 0, last = 0;
    bool active = false;
    void reset() noexcept { *this = {}; }
    bool continues(int cmd, int index, const void* entity, std::uint32_t item,
                   int hp, double now) const noexcept {
        const auto gap = std::int64_t(cmd) - command;
        return active && target == index && identity == entity && weapon == item &&
               hp <= health && gap >= 0 && gap <= 1 && std::isfinite(now) && now >= last;
    }
    double observe(int cmd, int index, const void* entity, std::uint32_t item,
                   int hp, double now) noexcept {
        if (!index || !entity || !std::isfinite(now)) { reset(); return 0; }
        if (!continues(cmd, index, entity, item, hp, now)) began = now;
        command = cmd; target = index; identity = entity; weapon = item;
        health = hp; last = now; active = true;
        return std::max(0.0, (now - began) * 1000.0);
    }
};
// One command's search duration and the time spanning consecutive commands
// are distinct. Neither starts at the first visible frame.
struct SearchDelay {
    ShotLogDelay timer;
    std::uint64_t generation = 0;
    std::uint32_t handle = 0;
    int no_point = 0, rejected = 0;
    PointFailures past{}, current{};
    bool pending_empty = false, pending_rejected = false;
    void observe(int cmd, int index, const void* entity, std::uint32_t weapon, int health,
                 std::uint64_t segment, std::uint32_t serial, double start,
                 PointFailures failures = {}, bool no_choice = false) noexcept {
        if (segment != generation || serial != handle) timer.reset();
        generation = segment;
        handle = serial;
        const int previous = timer.command;
        const bool continuous = timer.continues(cmd, index, entity, weapon, health, start);
        timer.observe(cmd, index, entity, weapon, health, start);
        if (!continuous) {
            no_point = rejected = 0;
            past = {};
        } else if (previous != cmd) {
            // Commit the previous result only once, even on a prediction rerun.
            no_point += pending_empty;
            rejected += pending_rejected;
            past.add(current);
        }
        current = failures;
        pending_rejected = no_choice && failures.any();
        pending_empty = no_choice && !failures.any();
    }
    void capture(ShotLogSnapshot& out, const void* entity, double end) const noexcept {
        if (!timer.active || timer.command != out.command || timer.identity != entity ||
            !std::isfinite(end) || end < timer.last) return;
        out.search_known = true;
        out.search_ms = (end - timer.last) * 1000.;
        out.search_span_ms = (end - timer.began) * 1000.;
        out.no_point_commands = no_point;
        out.rejected_commands = rejected;
        out.point_failures = past;
        out.point_failures.add(current);
    }
};
// Labels are local diagnostic categories, not authoritative server verdicts.
inline const char* shot_log_miss_reason(unsigned reason, unsigned flags, bool ray_known,
                                       bool correction_evidence = false) noexcept {
    if (reason == 3) return "no matched fire before death";
    if (reason == 4) return "unregistered shot";
    if (reason == 2 && ray_known) return "prediction error";
    // validate_shot_record sets four independent bits: 0x2 expired window,
    // 0x4 timing mismatch, 0x8 history discontinuity and 0x10 missing tick.
    if (flags & 0x1Eu) return "backtrack failure";
    if (!ray_known) return "insufficient shot data";
    if (reason == 1) return "spread / obstruction";
    if (reason == 0 && correction_evidence) return "correction";
    return "insufficient shot data";
}
inline float shot_desync(std::uint32_t eye_bits, float feet_yaw) noexcept {
    const auto eye = std::bit_cast<float>(eye_bits);
    return std::remainder(eye - feet_yaw, 360.f);
}
inline std::string shot_log_metadata(const ShotLogSnapshot* shot) {
    std::string bt = "n/a", angle = "n/a", delay = "n/a";
    if (shot && shot->valid) {
        angle = shot_log_real(shot->desync, "\xc2\xb0");
        if (shot->timing_known)
            bt = shot_log_integer(std::int64_t(shot->client_tick) - shot->requested_tick) + " ticks";
        if (shot->delay_known) delay = shot_log_real(shot->delay_ms, "ms");
    }
    auto text = " (bt: " + bt + ", desync: " + angle + ", delay: " + delay;
    if (shot && shot->valid && shot->backtrack_audit.hit_first) {
        const auto& audit = shot->backtrack_audit;
        const char* position = audit.predicted_ticks ? "extrapolated" : audit.candidate_count == 1 ? "only" :
            audit.source_tick == audit.candidate_newest_tick ? "newest" :
            audit.source_tick == audit.candidate_oldest_tick ? "oldest" : "interior";
        text += std::string(", record: ") + position +
                (audit.corrected_pose ? ", anim: corrected" : ", anim: captured");
        if (audit.predicted_ticks)
            text += ", predicted: +" + shot_log_integer(audit.predicted_ticks);
        if (audit.scanned) {
            text += ", tick: " + shot_log_integer(audit.requested_tick) +
                    ", scans: " + shot_log_integer(audit.scanned) +
                    ", eligible: " + shot_log_integer(audit.candidate_count) +
                    ", skipped: " + shot_log_integer(audit.skipped) +
                    ", rejected: " + shot_log_integer(audit.rejected);
            if (shot->search_known) {
                text += ", search cmd: " + shot_log_real(shot->search_ms, "ms") +
                        ", search span: " + shot_log_real(shot->search_span_ms, "ms") +
                        ", empty cmds: " + shot_log_integer(shot->no_point_commands) +
                        ", rejected cmds: " + shot_log_integer(shot->rejected_commands);
                const auto& failures = shot->point_failures;
                if (failures.any())
                    text += ", failed points: record=" + shot_log_integer(failures.record) +
                            " path=" + shot_log_integer(failures.path) +
                            " final=" + shot_log_integer(failures.final_check);
                if (shot->reserve_point) text += ", reserve point";
            }
        }
        if (audit.minimum_damage > 0)
            text += ", min: " + shot_log_integer(audit.minimum_damage) +
                    (audit.damage_override ? " (override)" : "");
    }
    return text + ")";
}
inline std::string format_registered_shot(std::string_view name, int group,
                                        int damage, int remaining, const ShotLogSnapshot* shot,
                                        bool ambiguous = false) {
    // Actual first, expected in parentheses only when different and unambiguous.
    if (ambiguous || !shot || !shot->valid) shot = nullptr;
    std::string hitgroup = shot_log_hitgroup(group);
    std::string dealt = shot_log_integer(damage);
    if (shot) {
        if (shot->expected_hitgroup >= 0 && group != shot->expected_hitgroup)
            hitgroup += "(" + std::string(shot_log_hitgroup(shot->expected_hitgroup)) + ")";
        if (shot->expected_damage >= 0 && damage != shot->expected_damage)
            dealt += "(" + shot_log_integer(shot->expected_damage) + ")";
    }
    return "Registered shot in " + shot_log_name(name) + "\xE2\x80\x99s " + hitgroup +
        " for " + dealt + " (remaining: " + shot_log_integer(remaining) + ")" +
        shot_log_metadata(shot);
}
inline std::string shot_log_backtrack_flags(unsigned flags) {
    std::string out;
    auto add = [&](const char* label) {
        if (!out.empty()) out += '+';
        out += label;
    };
    if (flags & 0x02u) add("expired");
    if (flags & 0x04u) add("timing");
    if (flags & 0x08u) add("teleport");
    if (flags & 0x10u) add("missing tick");
    return out;
}
inline std::string format_history_reset(std::uint64_t captured, std::uint64_t current,
                                        const lagcomp::HistoryResetEvent* event) {
    auto out = "shot_generation=" + std::to_string(captured) +
               " current_generation=" + std::to_string(current);
    if (!event || event->before != captured || !event->reason)
        return out + " reset_reason=unavailable";
    const auto& context = event->context;
    const auto tick = [](std::optional<std::int32_t> value) {
        return value ? std::to_string(*value) : std::string("n/a");
    };
    const auto server_tick = [](const std::optional<lagcomp::HistoryClocks>& value) {
        return value ? std::to_string(value->server_tick) : std::string("n/a");
    };
    const auto real_time = [](const std::optional<lagcomp::HistoryClocks>& value) {
        if (!value) return std::string("n/a");
        char text[32]{};
        std::snprintf(text, sizeof(text), "%.9g", double(value->real_time));
        return std::string(text);
    };
    return out + " reset_reason=" + event->reason +
           " reset_generation=" + std::to_string(event->after) +
           " server_tick_before=" + server_tick(context.previous) +
           " server_tick_after=" + server_tick(context.current) +
           " real_time_before=" + real_time(context.previous) +
           " real_time_after=" + real_time(context.current) +
           " receive_tick_before=" + std::to_string(event->previous_receive) +
           " receive_tick_after=" + tick(context.receive_tick) +
           " sim_tick_before=" + std::to_string(event->previous_simulation) +
           " sim_tick_after=" + tick(context.simulation_tick);
}
inline std::string shot_log_guard_label(const char* guard) {
    if (!guard || !*guard) return "unknown guard";
    const std::string_view g(guard);
    if (g == "player_health_nonpositive") return "target already dead";
    if (g == "player_handle_changed" || g == "handle_changed") return "target handle changed";
    if (g == "history_changed") return "target history reset";
    if (g == "no_active_history") return "no active target history";
    if (g == "hidden") return "target dormant/hidden";
    if (g == "missing_snapshot") return "missing resolver snapshot";
    if (g == "consumed_or_invalidated") return "invalidated fire batch";
    if (g == "player_lookup_failed") return "target entity gone";
    return std::string("resolver guard: ") + guard;
}
inline std::string shot_log_correction_cause(const ShotLogSnapshot& shot,
                                             const MissDiagnostics& d) {
    if (shot.extrapolation_error && shot.extrapolation_ticks > 0) {
        if (shot.position_error_known && std::isfinite(shot.position_error))
            return "extrapolation (" + shot_log_real(shot.position_error, "u") + ")";
        return "extrapolation";
    }
    if (d.has_correction_context &&
        ((d.record_flags & 0x200u) || (d.eval_flags & 0x20u) || d.defensive_tickbase ||
         d.defensive_breaking_lc || d.defensive_fake_update)) {
        if (d.defensive_tickbase)
            return "defensive (tickbase)";
        if (d.defensive_breaking_lc || (d.eval_flags & 0x20u))
            return "defensive (lc)";
        if (d.defensive_fake_update)
            return "defensive (fake update)";
        return "defensive";
    }
    if (d.has_correction_context && !shot.position_error_known &&
        (shot.extrapolation_ticks > 0 || (d.eval_flags & 0x10u))) {
        if (shot.extrapolation_ticks > 0)
            return "extrapolation (" + shot_log_integer(shot.extrapolation_ticks) + "t)";
        return "extrapolation";
    }
    if (d.has_correction_context &&
        ((d.eval_flags & 0x08u) ||
         (shot.record_known && shot.extrapolation_ticks == 0 &&
          shot.pose_tick != shot.requested_tick))) {
        return "interpolation";
    }
    if (shot.animation_desync && shot.animation_evidence && shot.extrapolation_ticks == 0)
        return "animation (desync)";
    if (d.has_correction_context && d.all_variants_intersected) {
        if (!(d.target_player_flags & 1u))
            return "animation (air)";
        if (d.target_duck_amount > 0.05f && d.target_duck_amount < 0.95f)
            return "animation (duck)";
        if (d.target_duck_amount >= 0.95f)
            return "animation (crouch)";
        return "animation (pose)";
    }
    if (!d.has_correction_context)
        return "correction";
    if (std::isfinite(d.target_eye_pitch) && std::fabs(d.target_eye_pitch) > 90.0f)
        return "resolver (pitch)";
    if (d.force_body_yaw)
        return "resolver (override)";
    if (d.resolver_index == 3u || (d.record_flags & 8u))
        return "resolver (on-shot)";
    if (d.target_any_jitter) {
        if (!d.target_two_way_jitter)
            return "jitter (random)";
        return "jitter (phase " + shot_log_integer(d.shot_phase) + ")";
    }
    if (d.resolver_state == 1u)
        return "resolver (freestand)";
    if (d.resolver_state == 2u || (d.record_flags & 0x20u))
        return "resolver (movement)";
    if (d.resolver_state == 3u)
        return "resolver (shared)";
    if (d.resolver_index == 1u || d.resolver_index == 2u) {
        constexpr const char* sides[]{"center", "right", "left"};
        return std::string("resolver (") + sides[d.resolver_attempt % 3u] + ")";
    }
    return "resolver (none)";
}
inline std::string shot_log_miss_cause(const ShotLogSnapshot& shot, unsigned reason,
                                       unsigned flags, bool ray_known,
                                       bool correction_evidence = false) {
    if (reason == 3) return "no matched fire before death";
    if (reason == 4) return "unregistered shot";
    const auto& d = shot.miss_diag;
    const auto& origins = shot.origin_log;
    const bool effective_ray_known = ray_known && !origins.unmatched_packet;

    if (d.stage == MissDiagStage::none) {
        const char* cause = shot_log_miss_reason(reason, flags, effective_ray_known, correction_evidence);
        if (reason <= 2 && origins.unmatched_packet)
            cause = "insufficient shot data";
        else if (reason == 2) {
            cause = "insufficient shot data";
            if (effective_ray_known && origins.saved_to_packet) {
                if (origins.packet_origin_used && *origins.saved_to_packet > shot_origin_mismatch_threshold)
                    cause = "prediction error";
                else if (origins.packet_to_impact)
                    cause = "impact reconstruction mismatch";
            }
        }
        if (shot.extrapolation_error && shot.extrapolation_ticks > 0 && reason == 0 &&
            effective_ray_known && correction_evidence && !(flags & 0x1Eu))
            cause = "extrapolation error";
        if (shot.animation_desync && shot.animation_evidence && shot.extrapolation_ticks == 0 &&
            reason == 0 && effective_ray_known && correction_evidence && !(flags & 0x1Eu))
            cause = "animation desync";
        return cause;
    }

    switch (d.stage) {
    case MissDiagStage::timeout_no_fire:
        if (d.raw_shot_flags & 0x1Eu)
            return "timeout (no weapon_fire >500ms, backtrack: " +
                   shot_log_backtrack_flags(d.raw_shot_flags) + ")";
        if (d.has_fire_packet && !d.matched_packet)
            return "timeout (no weapon_fire >500ms, packet desync)";
        return "timeout (no weapon_fire >500ms)";
    case MissDiagStage::hit_different_player:
        return "hit different player (#" + shot_log_integer(d.actual_hurt_victim) + ")";
    case MissDiagStage::multi_hurt_batch:
        return "ambiguous multi-hurt in batch";
    case MissDiagStage::unisolated_hurt_batch:
        return "fire batch mismatch on hurt";
    case MissDiagStage::death_before_impact:
        return d.target_died_same_tick ? "target died before bullet_impact"
                                       : "local death before bullet_impact";
    case MissDiagStage::classified_ray:
        break;
    case MissDiagStage::none:
        break;
    }

    if (reason == 2) {
        if (effective_ray_known && origins.saved_to_packet) {
            if (origins.packet_origin_used && *origins.saved_to_packet > shot_origin_mismatch_threshold)
                return "prediction error (" + shot_log_real(*origins.saved_to_packet, "u") + ")";
            if (origins.packet_to_impact)
                return "impact reconstruction mismatch (" +
                       shot_log_real(*origins.packet_to_impact, "u") + ")";
            return "prediction / origin shift (" +
                   shot_log_real(*origins.saved_to_packet, "u") + ")";
        }
        const std::string shift =
            d.origin_shift_units >= 0.0f ? shot_log_real(d.origin_shift_units, "u") : "n/a";
        if (origins.unmatched_packet)
            return "prediction error (packet desync, shift " + shift + ")";
        if (!d.has_fire_packet)
            return "prediction error (no fire packet, shift " + shift + ")";
        if (!d.unique_fire)
            return "prediction error (rapid fire, shift " + shift + ")";
        return "prediction error (origin shift " + shift + ")";
    }

    if (flags & 0x1Eu)
        return "backtrack failure (" + shot_log_backtrack_flags(flags) + ")";

    if (reason == 1) {
        if (!d.confirmed_impact) return "no bullet_impact (unconfirmed ray)";
        if (d.ray_tests_disabled) return "ray tests disabled";
        if (!d.has_origin_and_dir) return "missing ray origin/direction";
        if (!d.has_hitboxes) return "missing target hitboxes";
        if (d.raw_shot_flags & 0x1Eu)
            return "backtrack failure (" + shot_log_backtrack_flags(d.raw_shot_flags) +
                   ", rapid fire)";
        if (effective_ray_known) return "spread / obstruction";
        if (origins.unmatched_packet) return "spread / obstruction (packet desync)";
        if (!d.unique_fire) {
            if (!d.has_log_snapshot) return "spread / obstruction (no shot log)";
            if (!d.log_fire_confirmed) return "spread / obstruction (fire unconfirmed)";
            return "spread / obstruction (rapid fire)";
        }
        return "spread / obstruction (incomplete ray)";
    }

    if (effective_ray_known && correction_evidence)
        return shot_log_correction_cause(shot, d);

    if (!d.ray_intersected_hitbox) {
        if (d.ray_tests_disabled) return "ray tests disabled";
        if (!d.has_origin_and_dir) return "missing ray origin/direction";
        if (!d.confirmed_impact) return "no bullet_impact";
        if (!d.has_hitboxes) return "missing target hitboxes";
        return "no hitbox intersection";
    }

    // Ray intersected the target hitbox; expose the exact gate that blocked full correction.
    if (!d.confirmed_impact) return "hitbox ray without bullet_impact";
    if (d.raw_shot_flags & 0x1Eu)
        return "backtrack failure (" + shot_log_backtrack_flags(d.raw_shot_flags) + ")";
    if (d.record_expired) return "backtrack expired (past sv_maxunlag)";
    if (!d.record_ready) return "extrapolated / unready record";
    if (!d.clear_path)
        return d.penetrated_path ? "occlusion / wallbang path mismatch"
                                 : "occlusion / autowall mismatch";
    // A feedback veto cannot establish why the server did not register damage.
    if (d.guard_rejection) return "unknown";
    if (d.target_died_same_tick) return "target died same tick";
    if (d.any_hurt_in_batch) return "other player hurt in batch";
    if (d.packet_origin_used)
        return "prediction error (eye shift " + shot_log_real(d.origin_shift_units, "u") + ")";
    if (!d.valid_impacts)
        return "wallbang origin shift (" + shot_log_real(d.origin_shift_units, "u") + ")";
    if (!d.batch_isolated) return "correction? (non-isolated multi-fire batch)";
    if (!d.has_fire_packet) return "correction? (no TE_FireBullets packet)";
    if (!d.matched_packet) return "correction? (TE_FireBullets key mismatch)";
    if (!d.direction_matches_packet)
        return "ray angle mismatch (" + shot_log_real(d.direction_delta_deg, "deg") +
               " vs packet)";
    if (correction_evidence && !d.unique_fire) {
        if (!d.has_log_snapshot) return "correction (no shot log)";
        if (!d.log_fire_confirmed) return "correction (fire unconfirmed)";
        return "correction (rapid fire)";
    }
    if (!d.unique_fire) return "correction? (rapid fire overlap)";
    return "unclassified hitbox miss";
}
inline std::string format_missed_shot(const ShotLogSnapshot& shot, unsigned reason,
                                     unsigned flags, bool ray_known,
                                     bool correction_evidence = false) {
    if (reason == 3)
        return "Shot outcome unknown for " + shot_log_name(shot.name) +
            " (no matched fire before death)" + shot_log_metadata(&shot);
    const std::string damage = shot.expected_damage >= 0 ? shot_log_integer(shot.expected_damage) : "n/a";
    const std::string hp = shot.last_known_health >= 0 ?
        shot_log_integer(shot.last_known_health) : "n/a";
    // Misses have no actual hurt values; do not fabricate actual(expected) pairs.
    const std::string cause = shot_log_miss_cause(shot, reason, flags, ray_known, correction_evidence);
    const auto* guard = shot.miss_diag.guard_rejection;
    const auto feedback = guard ? " (resolver feedback skipped: " + shot_log_guard_label(guard) + ")"
                                : std::string{};
    const auto outcome = cause == "unknown" ? std::string("Missed shot (cause unknown)")
                                            : "Missed shot due to " + cause;
    return outcome +
        " in " + shot_log_name(shot.name) + "\xE2\x80\x99s " + shot_log_hitgroup(shot.expected_hitgroup) +
        " for " + damage + " (remaining: " + hp + ")" + shot_log_metadata(&shot) + feedback;
}
class ShotLogBook {
public:
    ConfigRegistries* configuration = nullptr; // borrowed, outlives the source runtime
    ShotLogDelay delay;
    std::array<SearchDelay, 64> searches{};
    ShotLogSnapshot draft;
    static double now() noexcept {
        return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }
    bool enabled() const noexcept {
        if (!configuration) return false;
        auto* node = find_config(configuration->descriptors, 0x0CE14F5Au);
        if (!node) return false;
        auto* descriptor = static_cast<ConfigDescriptor*>(node);
        return descriptor->type == ConfigType::boolean &&
            static_cast<BooleanConfig*>(descriptor)->value != 0;
    }
    void clear() noexcept {
        for (auto& shot : shots_) shot = {};
        cursor_ = 0; next_order_ = 0; delay.reset(); searches = {}; draft = {};
    }
    void add(ShotLogSnapshot shot) {
        shot.valid = true;
        shot.publication_order = next_order_++;
        shots_[cursor_++ % shots_.size()] = std::move(shot);
    }
    void cancel(int command) noexcept {
        for (auto& shot : shots_)
            if (shot.valid && shot.command == command && !shot.fired)
                shot = {};
        if (draft.command == command)
            draft = {};
    }
    ShotLogSnapshot* find(int command, int id) noexcept {
        for (auto& shot : shots_)
            if (shot.valid && shot.command == command && shot.id == id) return &shot;
        return nullptr;
    }
    // Engine weapon_fire is ordered, but player_hurt has no command/shot id.
    // Never pick an arbitrary snapshot when more than one can explain a hurt.
    void confirm_fire(std::uint32_t weapon, double time) noexcept {
        ShotLogSnapshot* best = nullptr;
        for (auto& shot : shots_)
            if (live(shot, time) && !shot.fired && shot.weapon == weapon &&
                (!best || shot.publication_order < best->publication_order)) best = &shot;
        if (best) best->fired = true;
    }
    // A fire event is assigned FIFO by weapon hash. Physical-ray diagnostics
    // require this snapshot to be the only unresolved fired shot of that weapon.
    bool uniquely_fired(int command, int id, double time) noexcept {
        auto* wanted = find(command, id);
        if (!wanted || !live(*wanted, time) || !wanted->fired || wanted->resolved)
            return false;
        unsigned count = 0;
        for (const auto& shot : shots_)
            if (live(shot, time) && shot.fired && !shot.resolved && shot.weapon == wanted->weapon)
                ++count;
        return count == 1;
    }
    struct Match { ShotLogSnapshot* shot = nullptr; bool ambiguous = false; };
    Match match_hit(int target, std::uint32_t weapon, double time) noexcept {
        (void)target;
        ShotLogSnapshot* single = nullptr;
        unsigned count = 0;
        for (auto& shot : shots_)
            if (live(shot, time) && shot.fired && !shot.resolved && shot.hurt_weapon == weapon) {
                single = &shot;
                ++count;
            }
        // Target preference is not proof: a bullet aimed at B can hit A.
        // More than one eligible fire is ambiguous even if targets differ.
        return count == 1 ? Match{single, false} : Match{nullptr, count > 1};
    }
private:
    static bool live(const ShotLogSnapshot& shot, double time) noexcept {
        return shot.valid && std::isfinite(time) && time >= shot.published_at &&
               time - shot.published_at <= 2.0;
    }
    std::array<ShotLogSnapshot, 150> shots_{};
    std::size_t cursor_ = 0;
    std::uint64_t next_order_ = 0;
};
// Shared by the production feedback callback and portable contract tests.
inline void log_missed_shot(ShotLogBook& book, misc::NormalLog& output,
                            ShotLogSnapshot fallback, unsigned reason,
                            unsigned flags, bool ray_known, bool correction_evidence = false) {
    if (!book.enabled()) return;
    auto* snapshot = book.find(fallback.command, fallback.id);
    if (!snapshot) snapshot = &fallback;
    if (!snapshot->hit_logged && !snapshot->resolved)
        output.write(format_missed_shot(*snapshot, reason, flags, ray_known, correction_evidence));
    snapshot->resolved = true;
}
} // namespace skeet::rage
