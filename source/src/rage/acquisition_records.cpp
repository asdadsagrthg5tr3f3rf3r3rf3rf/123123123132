#include "skeet/rage/reliable_records.hpp"
#include "skeet/lagcomp/command_history_window.hpp"
#include "skeet/rage/acquisition.hpp"
#include "skeet/rage/single_target.hpp"
#include "skeet/rage/preamble.hpp"
#include "skeet/rage/feedback_owner.hpp"
#include "skeet/engine/interface_call.hpp"
#include "skeet/movement/extrapolation.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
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
    if (use_hit_priority(frame)) {
        const auto& audit = evaluation.backtrack_audit;
        if (audit.used_fallback_record || !audit.selection_succeeded) return false;
        if (evaluation.extrapolated) {
            if (!matches_projected_pose(*cached, evaluation.source_record, evaluation.record,
                    evaluation.requested_tick, audit.source_tick, evaluation.source_receive_tick,
                    evaluation.extrapolation_ticks)) return false;
        } else if (evaluation.extrapolation_ticks || audit.source_tick != evaluation.requested_tick ||
                   !matches_recorded_pose(*cached, evaluation.source_record, evaluation.record,
                                          evaluation.requested_tick, nullptr, audit.resolver_advanced)) return false;
    }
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
namespace {
bool scan_prepared_record(AcquisitionStorage& storage, PreambleState& state,
                          const AcquisitionRecordBindings& bindings, void* player,
                          client::PlayerState& cached, unsigned ordinal, unsigned age,
                          unsigned initial_flags, unsigned output_flags, bool clear_neck) {
    auto& candidate = storage.candidates[ordinal];
    auto& slot = storage.evaluations[ordinal];
    auto& audit = slot.backtrack_audit;
    auto scan = slot.settings.scan_policy();
    const bool original_additional = scan.additional_hypotheses;
    TargetRecordPolicy policy{{scan.hitboxes, slot.record.header.flags, 0, scan.prefer_body},
                              initial_flags,
                              scan.additional_hypotheses};
    if (!prepare_target_record_policy(policy, output_flags, age,
                                      std::uint8_t(bindings.body_disablers))) {
        audit.selection.rejection = lagcomp::HistorySelectionReject::scan_policy_rejected;
        return false;
    }
    scan.hitboxes = policy.body.hitboxes;
    if (slot.settings.hit_first && (slot.record.header.flags & 0x80U))
        scan.hitboxes.safe |= scan.hitboxes.regular;
    if (clear_neck)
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
    return true;
}
}
void prepare_and_submit_target_records(PreambleState& state, PreambleResult& preamble,
                                       AcquisitionStorage& storage, void* player,
                                       client::PlayerState& cached,
                                       AcquisitionTargetSettings& settings,
                                       const TargetPreparationBindings& preparation,
                                       const RecordCandidateBindings& timing,
                                       const AcquisitionRecordBindings& bindings) {
    auto& frame = *preamble.frame;
    const bool hit_first = use_hit_priority(frame);
    if (cached.history.count > cached.history.records.size()) return;
    AcquisitionTargetTicks legacy;
    if (!hit_first)
        legacy = acquisition_target_ticks(frame, player, cached, settings, preparation, timing);
    const auto& ticks = legacy.values;
    const auto initial_flags = legacy.descriptor_flags;
    auto* network = static_cast<std::byte*>(player) + 8;

    // These values are invariant for every historical tick of this target in
    // the current command. Resolve them once instead of repeating entity/weapon,
    // feedback and history checks for every candidate record.
    const auto entity_index = engine::invoke<std::uint32_t>(network, 10);
    if (!entity_index || entity_index > 64) return;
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
        usable = current == &cached && target_history_is_usable(current->native, current->history, frame,
                                                       entity_index, bindings.interval);
    }

    if (hit_first && (!usable || !cached.history.find(0) || !cached.history_continuity.active ||
                      storage.search_count >= storage.searches.size() ||
                      cached.history_continuity.replaying ||
                      cached.history_continuity.interval != bindings.interval ||
                      timing.interval != bindings.interval ||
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

    const lagcomp::HistoryTickTiming audit_timing{
        bindings.history.current_time, field<float>(&frame, 0x198),
        bindings.history.interpolation, bindings.interval,
        bindings.history.maximum_unlag_ms,
        std::bit_cast<std::int32_t>(frame.field_d4),
        std::bit_cast<std::int32_t>(frame.field_18c), nullptr, nullptr, nullptr,
        bindings.history.command_tick,
        bindings.history.ping_spike_rewind_ticks};
    auto audit_window = hit_first && storage.search_count
        ? storage.window : lagcomp::command_history_window(frame, audit_timing);
    if (hit_first && !storage.search_count) constrain_record_window(audit_window, frame, timing);
    if (hit_first && !audit_window.valid) return;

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
    if (cached.history.count && cached.history.find(0) && cached.history.find(cached.history.count - 1)) {
        common_audit.history_newest_tick = cached.history.at(0).header.simulation_tick;
        common_audit.history_oldest_tick =
            cached.history.at(cached.history.count - 1).header.simulation_tick;
    }
    if (hit_first) {
        const auto plan = plan_records(cached, audit_window.ticks.first, audit_window.ticks.last);
        const auto& head = cached.history.at(0);
        const bool predict = bindings.history.extrapolation.movement.rework &&
            cached.history.count >= 3 && head.header.simulation_tick < audit_window.ticks.last &&
            !(head.header.flags & 0x200U) && published_stamp(cached, 0, head);
        if (!plan.remaining && !predict) return;
        // find_target_record also checks continuity against the native network position.
        lagcomp::HistoryCursor native(cached.history_continuity);
        native.previous = cached.native.cached_origin;
        if (!native.advance(head.header)) return;
        if (!storage.search_count) {
            storage.window = audit_window;
            storage.timing = timing;
        }
        common_audit.candidate_count = std::popcount(plan.remaining);
        common_audit.candidate_newest_tick = plan.first_tick;
        common_audit.candidate_oldest_tick = plan.last_tick;
        common_audit.records_in_window = int(plan.in_window);
        common_audit.newest_record_in_window = plan.newest;
        common_audit.oldest_record_in_window = plan.oldest;
        storage.scan_buffers.models[entity_index & 63U].header = nullptr;
        auto& result = storage.scan_buffers.results[entity_index & 63U];
        result.reset();
        result.failures = {};
        auto& search = storage.searches[storage.search_count++];
        search = {plan, cached.history_continuity, common_audit, settings, entity_index,
                  cached.history.first, options, candidate_health, -1, predict, bindings.clear_safe_neck};
        search.settings.hit_first = true;
        return;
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
                const auto rejection = failed.rejection;
                failed = common_selection;
                failed.attempted = true;
                failed.requested_tick = slot.requested_tick;
                failed.rejection = rejection;
                slot.requested_tick = -1;
                continue;
            }
        }
        if (audit_window.adaptive &&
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
        if (!scan_prepared_record(storage, state, bindings, player, cached, ordinal, age,
                                  initial_flags, output_flags, bindings.clear_safe_neck)) break;
        ++state.evaluation_count;

        // A non-lag-compensated fallback produces one current extrapolated pose,
        // independent of the requested tick list. Do not queue duplicate scans.
        if (!usable)
            break;
    }
}
namespace {
bool search_is_current(const RecordSearch& search, const client::PlayerState& player) noexcept {
    const auto& live = player.history_continuity;
    return search.history.matches(live) && !live.replaying &&
           live.simulation_tick == search.history.simulation_tick &&
           live.receive_tick == search.history.receive_tick &&
           player.history.first == search.ring_first &&
           player.history.count == unsigned(search.audit.history_count);
}

bool prepare_next_record(RecordSearch& search, AcquisitionStorage& storage,
                         client::CommandFrame& frame, const AcquisitionRecordBindings& bindings,
                         client::PlayerState& cached, void* target, unsigned ordinal,
                         unsigned age, bool predicted) {
    lagcomp::HistoryProfileScope profile(predicted ? lagcomp::HistoryStage::extrapolate
                                                  : lagcomp::HistoryStage::prepare_record);
    auto& slot = storage.evaluations[ordinal];
    const auto* source = cached.history.find(age);
    if (!source || !published_stamp(cached, age, *source)) return false;
    const auto& window = storage.window;
    const int tick = source->header.simulation_tick;
    const int receive = source->header.receive_tick;
    const int requested = predicted
        ? projected_record_tick(frame, target, cached, storage.timing, window.ticks.first,
                                window.ticks.last) : tick;
    int final_tick;
    if ((predicted && (requested < 0 || requested <= tick)) ||
        !window.final_command_tick(requested, requested, storage.correction, bindings.interval,
                                   storage.command_cap, final_tick) || !usable_pose(*source))
        return false;
    slot.settings = search.settings;
    slot.target_handle = search.history.handle;
    slot.selected_history = search.history;
    slot.requested_tick = requested;
    slot.source_receive_tick = receive;
    slot.extrapolated = predicted;
    slot.ballistic_evaluations = 0;
    slot.backtrack_audit = search.audit;
    auto& audit = slot.backtrack_audit;
    audit.requested_tick = requested;
    audit.source_tick = tick;
    audit.corrected_pose = cached.recorded_poses[(cached.history.first + age) & 31U].corrected;
    const lagcomp::HistorySelectionHint hint{window, source, age, tick, receive};
    // A request for an exact pose must never trigger movement prediction.
    const auto options = predicted ? 1U : search.options & ~1U;
    unsigned flags = 0;
    if (!lagcomp::select_target_history_record(frame, target, requested, options, slot.record, flags,
            bindings.history, bindings.bone_runtime, bindings.live_movement, bindings.live_budget,
            &slot.source_record, &slot.extrapolation_ticks, &audit, &hint) ||
        !search_is_current(search, cached) || slot.source_record != source ||
        !window.accepts_pose(requested, slot.record.header.simulation_tick))
        return false;
    if (predicted) {
        if ((flags & 0x70U) != 0x20U ||
            !matches_projected_pose(cached, source, slot.record, requested, tick, receive,
                                    slot.extrapolation_ticks)) return false;
    } else if ((flags & 0x70U) || slot.extrapolation_ticks ||
               !published_stamp(cached, age, *source) || !usable_pose(slot.record) ||
               !prepared_from_source(*source, slot.record, tick, audit.resolver_advanced)) return false;
    audit.prepared_tick = slot.record.header.simulation_tick;
    audit.predicted_ticks = slot.extrapolation_ticks;
    audit.selection_succeeded = audit.selection.accepted;
    return audit.selection_succeeded;
}

bool scan_next(RecordSearch& search, AcquisitionStorage& storage, client::CommandFrame& frame,
               PreambleState& state, const AcquisitionRecordBindings& bindings, bool predicted) {
    const auto ordinal = state.evaluation_count;
    if (ordinal >= storage.evaluations.size() || ordinal >= storage.candidates.size()) {
        search.plan.remaining = 0;
        search.predict = false;
        return false;
    }
    auto* cached = bindings.players.find(search.entity);
    auto* target = engine::invoke<void*>(bindings.scanner.targeting.entity_list, 3, search.entity);
    if (!cached || !search_is_current(search, *cached) || !target ||
        reinterpret_cast<std::uintptr_t>(target) != search.history.entity ||
        *engine::invoke<const std::uint32_t*>(target, 2) != search.history.handle ||
        !target_is_eligible(bindings.scanner.targeting, target)) {
        search.plan.remaining = 0;
        search.predict = false;
        return false;
    }
    const auto age = predicted ? 0U : search.plan.take();
    if (predicted) search.predict = false;
    if (!prepare_next_record(search, storage, frame, bindings, *cached, target, ordinal,
                             age, predicted)) {
        ++search.audit.skipped;
        return false;
    }
    auto& candidate = storage.candidates[ordinal];
    auto& slot = storage.evaluations[ordinal];
    candidate = {};
    candidate.entity_index = search.entity;
    candidate.health = search.health;
    const unsigned descriptor = search.settings.words[0] ? 4U : 0U;
    auto& completed = state.completed[ordinal >> 5];
    const unsigned bit = 1U << (ordinal & 31U);
    completed &= ~bit;
    slot.backtrack_audit.scanned = ++search.audit.scanned;
    if (!scan_prepared_record(storage, state, bindings, target, *cached, ordinal, age,
                              descriptor, predicted ? 0x20U : 0U, search.clear_neck)) return false;
    const bool hit = (completed & bit) != 0;
    if (search.retained < 0) {
        search.retained = int(ordinal);
        ++state.evaluation_count;
    } else {
        // Keep the best failed scan for the existing stop predictor. Failed
        // attempts must not evict an already validated slot belonging to another target.
        completed &= ~bit;
        const auto index = unsigned(search.retained);
        if (hit || (!storage.candidates[index].primary.damage &&
                    slot.ballistic_evaluations > storage.evaluations[index].ballistic_evaluations)) {
            copy_acquisition_evaluation(storage.evaluations[index], slot);
            storage.candidates[index] = candidate;
        }
        if (hit) state.completed[index >> 5] |= 1U << (index & 31U);
    }
    // A scratch evaluation may have been promoted into the retained slot.
    if (hit) storage.scan_buffers.results[search.entity & 63U].bind(
        storage.evaluations[unsigned(search.retained)].record);
    return hit;
}
}

bool next_record_batch(TargetBatch& batch, AcquisitionStorage& storage,
                       client::CommandFrame& frame, PreambleState& state,
                       const AcquisitionRecordBindings& bindings, float tick_correction) {
    if (!storage.search_count || !std::isfinite(tick_correction)) return false;
    const auto lerp = field<float>(&frame, 0x198);
    if (!std::isfinite(lerp)) return false;
    storage.correction = std::max(lerp, tick_correction);
    storage.command_cap = std::int64_t(field<std::int32_t>(&frame, 0x144)) +
                          std::bit_cast<std::int32_t>(frame.field_18c);
    // All points from this batch failed. Keep its leading candidate available
    // to post-firing movement if there is no replacement.
    for (unsigned i = 0; i < storage.search_count; ++i) {
        auto& search = storage.searches[i];
        if (search.retained < 0) continue;
        const unsigned slot = unsigned(search.retained);
        if (state.completed[slot >> 5] & (1U << (slot & 31U))) ++search.audit.rejected;
    }
    state.completed.fill(0);
    const bool found = next_record_wave(std::span(storage.searches).first(storage.search_count),
        [&](RecordSearch& search, bool predicted) {
            return scan_next(search, storage, frame, state, bindings, predicted);
        });
    if (!found) return false;
    batch = collect_target_candidates(storage.candidates, state.completed, state.flags,
                                      state.target_mask, true);
    return batch.count != 0;
}
} // namespace skeet::rage
