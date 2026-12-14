#include "skeet/rage/reliable_records.hpp"
#include "skeet/lagcomp/command_history_window.hpp"
#include "skeet/rage/acquisition.hpp"
#include "skeet/rage/preamble.hpp"
#include "skeet/rage/feedback_owner.hpp"
#include "skeet/engine/interface_call.hpp"
#include "skeet/movement/extrapolation.hpp"
#include <algorithm>
#include <cstring>

namespace skeet::rage {
namespace {
template <class T> T field(const void* object, std::ptrdiff_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof(value));
    return value;
}
bool convar_nonzero(const void* object) noexcept {
    for (;;) {
        const auto* parent = field<const void*>(object, 0x1C);
        if (parent == object)
            break;
        object = parent;
    }
    return field<std::uint32_t>(object, 0x30) !=
           std::uint32_t(reinterpret_cast<std::uintptr_t>(object));
}
}
bool validate_acquired_shot(const TargetCandidate& candidate, const AcquisitionEvaluation& evaluation,
                            const client::CommandFrame& frame, const AcquisitionRecordBindings& b,
                            float tick_correction, std::int32_t& final_tick) {
    if (use_hit_priority(frame)) {
        const auto minimum = std::bit_cast<std::int32_t>(evaluation.settings.words[5]);
        if (minimum < 1 || candidate.primary.damage < minimum) return false;
    }
    const auto* cached = b.players.find(candidate.entity_index);
    if (!cached || !evaluation.selected_history.active)
        return false;
    const auto& selected = evaluation.selected_history;
    const auto& live = cached->history_continuity;
    if (!selected.matches(live) || live.handle != evaluation.target_handle ||
        live.interval != b.interval || !(evaluation.record.header.flags & 4U))
        return false;
    auto* target = engine::invoke<void*>(b.scanner.targeting.entity_list, 3, candidate.entity_index);
    if (reinterpret_cast<std::uintptr_t>(target) != selected.entity ||
        !target_is_eligible(b.scanner.targeting, target) ||
        *engine::invoke<const std::uint32_t*>(target, 2) != evaluation.target_handle)
        return false;
    if (!evaluation.backtrack_audit.used_fallback_record &&
        !lagcomp::history_source_is_current(cached->history, live,
            evaluation.backtrack_audit.source_tick, evaluation.source_receive_tick))
        return false;
    if (use_hit_priority(frame) &&
        (evaluation.backtrack_audit.used_fallback_record || evaluation.extrapolated ||
         evaluation.extrapolation_ticks != 0 ||
         evaluation.backtrack_audit.source_tick != evaluation.requested_tick ||
         !matches_recorded_pose(*cached, evaluation.source_record, evaluation.record,
                                evaluation.requested_tick)))
        return false;
    const float lerp = field<float>(&frame, 0x198);
    if (!std::isfinite(lerp) || !std::isfinite(tick_correction))
        return false;
    const lagcomp::HistoryTickTiming timing{
        b.history.current_time, lerp, b.history.interpolation, b.interval,
        b.history.maximum_unlag_ms, std::bit_cast<std::int32_t>(frame.field_d4),
        std::bit_cast<std::int32_t>(frame.field_18c), nullptr, nullptr, nullptr,
        b.history.command_tick, b.history.ping_spike_rewind_ticks};
    const auto window = lagcomp::command_history_window(frame, timing);
    const auto cap = std::int64_t(field<std::int32_t>(&frame, 0x144)) + timing.tick_18c;
    return window.final_command_tick(evaluation.requested_tick,
        evaluation.record.header.simulation_tick, std::max(lerp, tick_correction), b.interval,
        cap, final_tick);
}
void prepare_and_submit_target_records(PreambleState& state, PreambleResult& preamble,
                                       AcquisitionStorage& storage, void* player,
                                       client::PlayerState& cached,
                                       std::span<const std::int32_t> ticks,
                                       const AcquisitionTargetSettings& settings,
                                       std::uint32_t initial_flags,
                                       const AcquisitionRecordBindings& bindings) {
    auto& frame = *preamble.frame;
    auto* network = static_cast<std::byte*>(player) + 8;

    // These values are invariant for every historical tick of this target in
    // the current command. Resolve them once instead of repeating entity/weapon,
    // feedback and history checks for every candidate record.
    const auto entity_index = engine::invoke<std::uint32_t>(network, 10);
    const auto health = engine::invoke<std::int32_t>(player, 122);
    PendingTargetDamage pending;
    const bool has_pending =
        pending_target_damage(feedback_owner_state(bindings.feedback_owner), pending);
    const auto candidate_health =
        scan_target_health(health, entity_index, has_pending ? &pending : nullptr);
    const auto target_handle = *engine::invoke<const std::uint32_t*>(player, 2);
    const bool lag_compensation_enabled = convar_nonzero(bindings.lag_compensation);

    bool usable = false;
    if (lag_compensation_enabled) {
        const auto* current = bindings.players.find(entity_index);
        usable = current && target_history_is_usable(current->native, current->history, frame,
                                                       entity_index, bindings.interval);
    }

    const bool hit_first = use_hit_priority(frame);
    if (hit_first && (!usable || ticks.empty() || !cached.history_continuity.active ||
                      cached.history_continuity.handle != target_handle ||
                      cached.history_continuity.entity != reinterpret_cast<std::uintptr_t>(player)))
        return;
    std::uint32_t options = (state.flags & 1U) ? 1U : 5U;
    if (state.flags & 8U)
        options |= 8U;
    const auto remembered_handle = bindings.remembered_target_handle == -1
                                       ? 0x1FFFU
                                       : std::uint32_t(bindings.remembered_target_handle) & 0xFFFFU;
    if (!(frame.flags & 0x4000U) && entity_index != remembered_handle)
        options &= ~1U;

    if (hit_first) options &= ~1U; // Never replace a recorded tick with a modeled pose.

    // Build the command window and its audit facts once per target, not once
    // per candidate. The previous implementation repeated the same history
    // traversal and min/max work for every requested tick.
    const lagcomp::HistoryTickTiming audit_timing{
        bindings.history.current_time, field<float>(&frame, 0x198),
        bindings.history.interpolation, bindings.interval,
        bindings.history.maximum_unlag_ms,
        std::bit_cast<std::int32_t>(frame.field_d4),
        std::bit_cast<std::int32_t>(frame.field_18c), nullptr, nullptr, nullptr,
        bindings.history.command_tick,
        bindings.history.ping_spike_rewind_ticks};
    const auto audit_window = lagcomp::command_history_window(frame, audit_timing);

    lagcomp::BacktrackRangeAudit common_audit{};
    common_audit.captured = true;
    common_audit.hit_first = hit_first;
    common_audit.minimum_damage = std::bit_cast<std::int32_t>(settings.words[5]);
    common_audit.damage_override = settings.option(0xE0) != 0;
    common_audit.command_number = frame.command_number_ac;
    common_audit.lag_compensation_enabled = lag_compensation_enabled;
    common_audit.command_tick = preamble.command ? preamble.command->tick : -1;
    common_audit.candidate_count = static_cast<std::int32_t>(ticks.size());
    if (!ticks.empty()) {
        const auto bounds = std::minmax_element(ticks.begin(), ticks.end());
        common_audit.candidate_oldest_tick = *bounds.first;
        common_audit.candidate_newest_tick = *bounds.second;
    }
    common_audit.history_count = static_cast<std::int32_t>(cached.history.count);
    if (cached.history.count) {
        common_audit.history_newest_tick = cached.history.at(0).header.simulation_tick;
        common_audit.history_oldest_tick =
            cached.history.at(cached.history.count - 1).header.simulation_tick;
    }
    if (audit_window.valid && audit_window.adaptive) {
        common_audit.records_in_window = 0;
        auto previous = cached.native.cached_origin;
        for (std::uint32_t history_age = 0; history_age < cached.history.count; ++history_age) {
            const auto& record = cached.history.at(history_age).header;
            const auto& origin = record.origin;
            const float dx = origin[0] - previous[0];
            const float dy = origin[1] - previous[1];
            const float dz = origin[2] - previous[2];
            if ((dy * dy + dx * dx) + dz * dz > 4096.0f)
                break;
            if (record.simulation_tick <= audit_window.ticks.last) {
                if (record.simulation_tick < audit_window.ticks.first)
                    break;
                ++common_audit.records_in_window;
                if (common_audit.newest_record_in_window < 0)
                    common_audit.newest_record_in_window = record.simulation_tick;
                common_audit.oldest_record_in_window = record.simulation_tick;
            }
            previous = origin;
        }
    }

    auto& common_selection = common_audit.selection;
    common_selection.adaptive = audit_window.adaptive;
    common_selection.window_valid = audit_window.valid;
    common_selection.arrival_tick = audit_window.arrival_tick
        ? audit_window.arrival_tick
        : static_cast<std::int32_t>(std::int64_t(audit_timing.tick_d4) + audit_timing.tick_18c);
    common_selection.window_first = audit_window.ticks.first;
    common_selection.window_last = audit_window.ticks.last;
    common_selection.window_corrected = audit_window.ticks.corrected;
    common_selection.rewind_limit_ticks = audit_window.rewind_limit_ticks;
    common_selection.minimum_bt_ticks = audit_window.minimum_bt_ticks;
    common_selection.maximum_bt_ticks = audit_window.maximum_bt_ticks;
    common_selection.ping_spike_rewind_ticks = audit_window.ping_spike_rewind_ticks;
    common_selection.lerp_ticks = audit_window.lerp_ticks;
    common_selection.maximum_unlag_ms = audit_timing.maximum_unlag_ms;
    common_selection.tick_d4 = audit_timing.tick_d4;
    common_selection.tick_18c = audit_timing.tick_18c;
    common_selection.command_cap = field<std::int32_t>(&frame, 0x144);
    common_selection.interval = audit_timing.interval;
    common_selection.view_lerp_seconds = audit_timing.latency_198;
    common_selection.interpolation_seconds = audit_timing.interpolation;
    common_selection.correction_seconds = audit_window.adaptive
        ? audit_window.correction_seconds
        : std::min(audit_timing.latency_198 + audit_timing.interpolation,
                   float(audit_timing.maximum_unlag_ms) * 0.001f);

    for (std::uint32_t age = 0; age < ticks.size(); ++age) {
        if (state.evaluation_count >= storage.evaluations.size() ||
            state.evaluation_count >= storage.candidates.size())
            break;
        const auto ordinal = state.evaluation_count;
        auto& candidate = storage.candidates[ordinal];
        auto& slot = storage.evaluations[ordinal];
        if (hit_first) candidate = {};
        candidate.flags = 0;
        candidate.entity_index = entity_index;
        candidate.health = candidate_health;
        reset_scan_point(candidate.primary);
        candidate.priority = 0;
        slot.requested_tick = ticks[age];
        slot.backtrack_audit = common_audit;
        auto& audit = slot.backtrack_audit;
        audit.requested_tick = slot.requested_tick;
        audit.selection.requested_tick = slot.requested_tick;
        slot.body_disabler_reasons = 0;
        slot.ballistic_evaluations = 0;
        slot.extrapolated = false;
        slot.extrapolation_ticks = 0;
        slot.target_handle = target_handle;
        slot.selected_history = cached.history_continuity;
        slot.source_receive_tick = 0;
        slot.settings = settings;
        slot.settings.hit_first = hit_first;

        std::uint32_t output_flags = 0;
        if (!usable) {
            if (!lagcomp::capture_extrapolated_record(frame, player, slot.record, output_flags,
                                                      bindings.extrapolation, bindings.bone_runtime,
                                                      bindings.live_movement, bindings.live_budget,
                                                      &slot.extrapolation_ticks)) {
                // The fallback is independent of the requested historical tick;
                // retrying it for every candidate would repeat the same expensive work.
                break;
            }
            slot.requested_tick = slot.record.header.simulation_tick;
            audit.used_fallback_record = true;
            audit.requested_tick = slot.requested_tick;
            audit.selection.requested_tick = slot.requested_tick;
            candidate.flags |= 4U;
            slot.source_record = reinterpret_cast<const lagcomp::LagRecord*>(
                std::uintptr_t(slot.record.header.field_00));
        } else {
            if (!lagcomp::select_target_history_record(
                    frame, player, slot.requested_tick, options, slot.record, output_flags,
                    bindings.history, bindings.bone_runtime, bindings.live_movement,
                    bindings.live_budget, &slot.source_record, &slot.extrapolation_ticks,
                    &slot.backtrack_audit)) {
                auto& failed = slot.backtrack_audit.selection;
                failed.adaptive = audit_window.adaptive;
                failed.window_valid = audit_window.valid;
                failed.arrival_tick = audit_window.arrival_tick
                    ? audit_window.arrival_tick
                    : static_cast<std::int32_t>(std::int64_t(audit_timing.tick_d4) + audit_timing.tick_18c);
                failed.window_first = audit_window.ticks.first;
                failed.window_last = audit_window.ticks.last;
                failed.window_corrected = audit_window.ticks.corrected;
                failed.rewind_limit_ticks = audit_window.rewind_limit_ticks;
                failed.minimum_bt_ticks = audit_window.minimum_bt_ticks;
                failed.maximum_bt_ticks = audit_window.maximum_bt_ticks;
                failed.ping_spike_rewind_ticks = audit_window.ping_spike_rewind_ticks;
                failed.lerp_ticks = audit_window.lerp_ticks;
                failed.maximum_unlag_ms = audit_timing.maximum_unlag_ms;
                failed.tick_d4 = audit_timing.tick_d4;
                failed.tick_18c = audit_timing.tick_18c;
                failed.command_cap = field<std::int32_t>(&frame, 0x144);
                failed.interval = audit_timing.interval;
                failed.view_lerp_seconds = audit_timing.latency_198;
                failed.interpolation_seconds = audit_timing.interpolation;
                failed.correction_seconds = audit_window.adaptive
                    ? audit_window.correction_seconds
                    : std::min(audit_timing.latency_198 + audit_timing.interpolation,
                               float(audit_timing.maximum_unlag_ms) * 0.001f);
                slot.requested_tick = -1;
                continue;
            }
        }
        if (hit_first && ((output_flags & 0x70U) || slot.extrapolation_ticks != 0 ||
            !slot.selected_history.matches(cached.history_continuity) ||
            !matches_recorded_pose(cached, slot.source_record, slot.record, slot.requested_tick,
                                   &audit.corrected_pose)))
            continue;
        if ((hit_first || audit_window.adaptive) &&
            !audit_window.accepts_pose(slot.requested_tick, slot.record.header.simulation_tick)) {
            audit.selection.rejection =
                slot.requested_tick != slot.record.header.simulation_tick
                    ? lagcomp::HistorySelectionReject::prepared_tick_mismatch
                    : lagcomp::HistorySelectionReject::prepared_outside_window;
            audit.requested_tick = slot.requested_tick;
            audit.prepared_tick = slot.record.header.simulation_tick;
            slot.requested_tick = -1;
            continue;
        }
        audit.requested_tick = slot.requested_tick;
        audit.prepared_tick = slot.record.header.simulation_tick;
        audit.source_tick = slot.source_record ? slot.source_record->header.simulation_tick : -1;
        slot.source_receive_tick = slot.source_record ? slot.source_record->header.receive_tick : 0;
        audit.selection_succeeded = audit.used_fallback_record || audit.selection.accepted;
        slot.extrapolated = bindings.extrapolation.movement.rework && slot.extrapolation_ticks > 0;
        auto scan = slot.settings.scan_policy();
        const bool original_additional = scan.additional_hypotheses;
        TargetRecordPolicy policy{{scan.hitboxes, slot.record.header.flags, 0, scan.prefer_body},
                                  initial_flags,
                                  scan.additional_hypotheses};
        if (!prepare_target_record_policy(policy, output_flags, age,
                                          std::uint8_t(bindings.body_disablers))) {
            audit.selection.rejection = lagcomp::HistorySelectionReject::scan_policy_rejected;
            break;
        }
        scan.hitboxes = policy.body.hitboxes;
        if (hit_first && (slot.record.header.flags & 0x80U))
            scan.hitboxes.safe |= scan.hitboxes.regular;
        if (bindings.clear_safe_neck)
            scan.hitboxes.safe &= ~0x200U;
        scan.prefer_body = policy.body.context_ready;
        const bool target_jittering =
            cached.yaw_sequence.any_jitter() ||
            (cached.history_continuity.active &&
             cached.resolver_state.matches_continuity(cached.history_continuity.handle,
                                                      cached.history_continuity.generation) &&
             cached.resolver_state.jittering);
        scan.additional_hypotheses =
            policy.delay_shot ||
            (original_additional && target_jittering && !(output_flags & 0x70U));
        slot.body_disabler_reasons = policy.body.disabler_reasons;
        slot.settings.words[1] = scan.hitboxes.regular;
        slot.settings.words[2] = scan.hitboxes.safe;
        if (output_flags & 0x40U)
            slot.settings.option(0xDD, 1);
        if (!scan.additional_hypotheses)
            slot.settings.option(0xE1, 0);
        candidate.prefer_body = scan.prefer_body;
        candidate.prefer_safe = scan.prefer_safe;
        candidate.weapon_priority_enabled = (slot.record.header.player_flags & 1U) != 0;
        candidate.target_state_flags = slot.record.header.flags;
        audit.scan_submitted = true;
        submit_acquisition_scan(storage, state, bindings.scanner, player, ordinal,
                                policy.evaluation_flags, bindings.settings_menu);
        ++state.evaluation_count;

        // This path runs synchronously. Older poses are fallbacks when the
        // fresher scan has no point meeting both damage and chance.
        if (hit_first && candidate.primary.damage > 0) break;

        // A non-lag-compensated fallback produces one current extrapolated pose,
        // independent of the requested tick list. Do not queue duplicate scans.
        if (!usable)
            break;
    }
}
} // namespace skeet::rage
