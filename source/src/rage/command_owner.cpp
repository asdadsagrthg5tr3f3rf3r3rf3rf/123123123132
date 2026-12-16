#include "skeet/rage/reliable_records.hpp"
#include "skeet/rage/pending_shot_publication.hpp"
#include "skeet/rage/feedback_owner.hpp"
#include "skeet/rage/command_owner.hpp"
#include "skeet/rage/acquisition_frame.hpp"
#include "skeet/rage/final_target_context.hpp"
#include "skeet/rage/post_firing.hpp"
#include "skeet/legit/runtime.hpp"
#include "skeet/movement/extrapolation.hpp"
#include <algorithm>
#include "targeting_pipeline_detail.hpp"
#include "scanning_detail.hpp"
#include <bit>
#include <cstring>
#include <cmath>

namespace skeet::rage {
namespace {
template <class T> T field(const void* object, std::ptrdiff_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}
FiringState firing_state(const client::CommandFrame& frame, std::uint8_t& send_packet) noexcept {
    FiringState result;
    result.flags = frame.flags;
    result.weapon_id = frame.weapon_id_d8;
    result.marker = frame.command_number_ac;
    result.previous_tick = frame.tick_base_c8;
    result.current_tick = std::bit_cast<std::int32_t>(frame.field_1d8);
    result.field_fc = frame.choke_limit_fc;
    result.field_15c = frame.choked_15c;
    result.field_1d4 = std::bit_cast<std::int32_t>(frame.field_1d4);
    result.field_198 = field<float>(&frame, 0x198);
    result.reference_angles = {frame.previous_command.angles[0], frame.previous_command.angles[1],
                               frame.previous_command.angles[2]};
    result.recoil = frame.recoil_angles_9c;
    result.origin = frame.origin_dc;
    result.bone_origin = frame.origin_10c;
    result.field_84 = frame.view_height_84;
    result.field_a8 = frame.player_field_a8;
    result.field_164 = frame.height_164;
    result.special_threshold = frame.postpone_fire_1e4;
    result.angle_step = frame.maximum_angle_step_1e8;
    result.send_packet = &send_packet;
    return result;
}
void publish_firing_state(client::CommandFrame& frame, const FiringState& state) noexcept {
    // These are the frame members written by readiness/angles/commit. The
    // remaining projection fields are inputs and retain their native bytes.
    frame.flags = state.flags;
    frame.tick_base_c8 = state.previous_tick;
    frame.origin_dc = state.origin;
    frame.view_height_84 = state.field_84;
}

}
void process_rage_command_phase2(CommandOwner& owner, void* player, void* weapon,
                                 client::Command& command, std::array<float, 3>& incoming,
                                 std::uint8_t& send_packet) {
    process_rage_command_phase2(owner.state, player, weapon, command, incoming, send_packet,
                                owner.phase2);
}
void process_rage_phase6(CommandOwner& owner, const client::CommandFrame& frame,
                         const client::Command& command) {
    process_rage_phase6(frame, command, owner.phase6);
}
void capture_rage_command_frame(CommandOwner& owner, const client::CommandFrame& frame) noexcept {
    capture_rage_command_frame(owner.state, frame);
}
void process_rage_command(CommandOwner& owner, client::CommandFrame& original, void* player,
                          client::Command& command, std::uint8_t& send_packet) {
    auto& state = owner.state;
    auto& storage = owner.acquisition;
    auto* feedback = feedback_owner_state(owner.post_firing.pending_shots.active);
    auto* logs = feedback && feedback->shot_log.enabled() ? &feedback->shot_log : nullptr;
    if (feedback && !logs) feedback->shot_log.clear();
    struct LogDelayScope {
        ShotLogBook* book;
        bool observed = false;
        ~LogDelayScope() { if (book && !observed) { book->delay.reset(); book->draft = {}; } }
    } log_delay_scope{logs};
    auto preamble = prepare_rage_command(state, original, command, player, storage, owner.preamble);
    switch (preamble.continuation) {
    case PreambleContinuation::no_weapon:
        storage.extrapolation_preview.clear();
        finish_rage_command(state, preamble, original, player, owner.tail,
                            PreambleTailEntry::return_only);
        return;
    case PreambleContinuation::inactive:
        storage.extrapolation_preview.clear();
        finish_rage_command(state, preamble, original, player, owner.tail,
                            PreambleTailEntry::actions);
        return;
    case PreambleContinuation::ammunition:
        finish_rage_command(state, preamble, original, player, owner.tail,
                            PreambleTailEntry::after_firing);
        return;
    case PreambleContinuation::single_target:
    case PreambleContinuation::multiple_targets:
        break;
    }
    auto& frame = *preamble.frame;
    auto& selected_command = *preamble.command;
    AcquisitionFrameBindings current(state, preamble, owner.preamble.prediction_time,
                                     owner.preamble.yaw_target.handle,
                                     owner.preamble.scheduler_flags, owner.single_target,
                                     owner.multiple_targets, owner.settings_menu);
    const bool single = preamble.continuation == PreambleContinuation::single_target;
    const auto search_start = logs ? ShotLogBook::now() : 0.0;
    bool acquired = true;
    if (single)
        acquired = acquire_single_target(state, preamble, storage, current.single);
    else
        acquire_multiple_targets(state, preamble, storage, current.multiple);
    auto& scanner = single ? current.single.records.scanner : current.multiple.records.scanner;
    TargetBatch batch;
    // A missing single selection jumps directly to54908, bypassing the
    // completion traversal, job drain and per-player cleanup.
    const bool hit_first = use_hit_priority(frame);
    if (acquired && hit_first)
        batch = collect_target_candidates(storage.candidates, state.completed, state.flags,
                                          state.target_mask, true);
    else if (acquired)
        batch = rank_completed_target_candidates(storage.candidates, state.completed, state.flags,
                                                 state.target_mask, scanner.targeting);
    const FinalTargetContextBindings final_target{scanner, owner.final_target.current_bone_counter,
                                                  owner.settings_menu, owner.final_target.jobs};
    auto choice = select_acquired_target_for_shot(batch, storage, frame, state, final_target,
        single ? current.single.records : current.multiple.records, owner.post_firing.tick_correction);
    if (logs && hit_first) {
        for (unsigned i = 0; i < storage.search_count; ++i) {
            const auto& search = storage.searches[i];
            auto& timing = logs->searches[search.entity & 63U];
            timing.observe(frame.command_number_ac, int(search.entity),
                reinterpret_cast<void*>(search.history.entity), frame.weapon_address, search.health,
                search.history.generation, search.history.handle, search_start);
            if (!choice.candidate) {
                if (search.audit.rejected) ++timing.rejected;
                else ++timing.no_point;
            }
        }
    }
    const auto evaluated_origin = frame.origin_dc;
    const auto previous_marker = owner.preamble.selected_marker;
    const auto previous_scheduler = owner.preamble.scheduler_flags;
    // Extrapolation visualization was removed; never publish preview geometry.
    storage.extrapolation_preview.clear();
    RageShotCommitState commit{state.flags, owner.preamble.scheduler_flags,
                               owner.preamble.selected_marker, send_packet};
    TargetFiringResult firing{
        batch.count ? TargetFiringStatus::rejected_batch : TargetFiringStatus::empty_batch, choice};
    if (choice.candidate) {
        if (logs) {
            auto* entity = engine::invoke<void*>(scanner.targeting.entity_list, 3, choice.candidate->entity_index);
            const double elapsed = logs->delay.observe(frame.command_number_ac,
                int(choice.candidate->entity_index), entity, frame.weapon_address,
                choice.candidate->health, ShotLogBook::now());
            logs->draft = {};
            logs->draft.command = frame.command_number_ac;
            logs->draft.client_tick = selected_command.tick; // before this shot rewrites tick_count
            logs->draft.timing_known = true;
            logs->draft.delay_ms = elapsed;
            if (hit_first) {
                const auto& timing = logs->searches[choice.candidate->entity_index & 63U];
                if (timing.timer.active && timing.timer.identity == entity) {
                    logs->draft.search_ms = (logs->delay.last - timing.timer.began) * 1000.0;
                    logs->draft.no_point_commands = timing.no_point;
                    logs->draft.rejected_commands = timing.rejected;
                }
            }
            logs->draft.delay_known = entity != nullptr;
            log_delay_scope.observed = entity != nullptr;
        }
        const auto& evaluation = acquisition_evaluation_for(storage, *choice.candidate);
        if (logs) {
            logs->draft.backtrack_audit = evaluation.backtrack_audit;
            // Match the exact command tick already used by the legacy bt field.
            logs->draft.backtrack_audit.command_tick = selected_command.tick;
            logs->draft.backtrack_audit.command_number = frame.command_number_ac;
        }
        const TargetFiringTiming timing{evaluation.requested_tick,
                                        evaluation.record.header.simulation_tick};
        auto firing_frame = firing_state(frame, send_packet);
        RageShotState shot{
            frame.flags, frame.weapon_id_d8, frame.postpone_fire_1e4, {}, frame.command_number_ac};
        auto readiness = owner.readiness;
        readiness.tick_interval = owner.preamble.interval;
        readiness.correction_time = 0.5f;
        readiness.enabled = owner.preamble.settings.automatic_fire.value != 0;
        readiness.mode_enabled = owner.preamble.settings.silent_aim.value != 0;
        readiness.send_mode = owner.preamble.send_mode;
        readiness.committed_marker = owner.preamble.selected_marker;
        readiness.command_marker = owner.preamble.current_sequence;
        if (frame.weapon_id_d8 == 64)
            readiness.revolver_gate =
                field<float>(reinterpret_cast<const void*>(std::uintptr_t(frame.weapon_address)),
                             owner.phase2.offsets.fire_state.next_secondary);
        readiness.scheduler_flags = commit.context_flags;
        const FiringTargetData target{*choice.candidate, timing.field_b4, timing.field_13c};
        const auto ready =
            evaluate_firing_readiness(firing_frame, target, preamble.firing, owner.firing_shared,
                                      selected_command, readiness);
        if (ready == FiringReadiness::retained_target)
            firing = {TargetFiringStatus::retained_target, choice};
        else if (ready == FiringReadiness::stopped)
            firing = {TargetFiringStatus::readiness_stopped, choice};
        else {
            auto post = owner.post_angles;
            post.player = player;
            post.enabled = owner.preamble.settings.automatic_fire.value != 0;
            post.send_mode = owner.preamble.send_mode;
            post.recoil_option = owner.preamble.settings.remove_recoil.value != 0;
            post.compensate_recoil =
                legit::recoil_compensation_enabled(
                    owner.tail.legit_settings,
                    std::uint32_t(std::int32_t(std::int8_t(frame.weapon_kind_124))),
                    owner.preamble.input) ||
                !post.recoil_option;
            commit.command_flags = owner.preamble.scheduler_flags;
            const targeting_detail::ShotRecordValidation validation{
                evaluation, frame, single ? current.single.records : current.multiple.records,
                owner.post_firing.tick_correction};
            firing = targeting_detail::aim_and_commit_target(
                choice, firing_frame, preamble.firing, selected_command, shot, commit, readiness,
                post,
                single ? current.single.records.bone_runtime
                       : current.multiple.records.bone_runtime, &validation);
        }
        publish_firing_state(frame, firing_frame);
        state.flags = commit.context_flags;
        if (firing.status == TargetFiringStatus::recorded) {
            std::memcpy(reinterpret_cast<std::byte*>(&frame) + 0xE8, shot.selected_aim_point.data(),
                        sizeof shot.selected_aim_point);
            owner.preamble.selected_marker = commit.last_committed_marker;
            owner.preamble.scheduler_flags = commit.command_flags;
        }
    }
    const auto& base = owner.post_firing;
    const auto& movement = base.movement;
    const PostFiringMovementBindings live_movement{owner.preamble.settings,
                                                   owner.preamble.input,
                                                   state.flags,
                                                   owner.preamble.scheduler_flags,
                                                   state.weapon_flags,
                                                   state.target_mask,
                                                   scanner.targeting,
                                                   movement.offsets,
                                                   scanner.ballistics,
                                                   scanner.source,
                                                   scanner.weapon_item_offset,
                                                   scanner.trace_filter_vtable,
                                                   scanner.trace_entities,
                                                   movement.prediction,
                                                   owner.preamble.prediction_time,
                                                   owner.preamble.yaw_target.handle};
    const auto& branch_prediction =
        single ? current.single.prediction : current.multiple.prediction;
    auto trace = branch_prediction.trace;
    trace.context_flags = state.flags;
    trace.weapon_flags = state.weapon_flags;
    trace.weapon = reinterpret_cast<void*>(std::uintptr_t(frame.weapon_address));
    const TargetPredictionBindings prediction{trace,
                                              branch_prediction.record_selection,
                                              branch_prediction.engine_trace,
                                              branch_prediction.local_maximum_speed,
                                              owner.preamble.scheduler_flags,
                                              &selected_command};
    const PostFiringBindings continuation{owner.preamble,
                                          live_movement,
                                          base.players,
                                          base.command_angles,
                                          final_target,
                                          base.scripts,
                                          base.diagnostics,
                                          base.pending_shots,
                                          base.shot_models,
                                          base.shot_index,
                                          base.entity_limit,
                                          base.tick_correction,
                                          nullptr,
                                          base.stop,
                                          base.simulation_capture,
                                          base.collision,
                                          prediction,
                                          scanner,
                                          single ? current.single.records.bone_runtime
                                                 : current.multiple.records.bone_runtime};
    const auto tail =
        continue_after_target_firing(state, preamble, storage, batch, firing, player, continuation);
    bool accuracy_valid = true;
    if (firing.status == TargetFiringStatus::recorded) {
        if (frame.weapon_address != original.weapon_address || frame.weapon_id_d8 != original.weapon_id_d8)
            accuracy_valid = false;
        else if (&frame == &original) {
            auto* weapon = reinterpret_cast<void*>(std::uintptr_t(frame.weapon_address));
            const float spread = engine::invoke<float>(weapon, 453);
            const float inaccuracy = engine::invoke<float>(weapon, 483);
            accuracy_valid = std::isfinite(spread) && spread >= 0 &&
                             std::isfinite(inaccuracy) && inaccuracy >= 0;
            if (accuracy_valid) {
                if (frame.weapon_id_d8 != 64)
                    frame.adjusted_spread_160 += spread - frame.spread_d0;
                frame.spread_d0 = spread;
                frame.inaccuracy_c4 = inaccuracy;
            }
        }
        accuracy_valid = accuracy_valid && std::isfinite(frame.spread_d0) && frame.spread_d0 >= 0 &&
            std::isfinite(frame.inaccuracy_c4) && frame.inaccuracy_c4 >= 0;
        if (accuracy_valid && (hit_first || (state.flags & 0x10U))) {
            const SpreadParameters parameters{std::uint32_t(frame.weapon_id_d8), std::int32_t(frame.field_b0),
                frame.spread_d0, frame.inaccuracy_c4, frame.weapon_field_100, frame.pellet_count_19c,
                owner.preamble.shotgun_patterns, frame.weapon_kind_124};
            prepare_spread_cache(state.spread, parameters, frame.adjusted_spread_160,
                std::uint32_t(frame.command_number_ac), true, owner.preamble.spread_tables,
                owner.preamble.random, owner.preamble.pattern, owner.preamble.trigonometry, true);
        }
    }
    finish_rage_command(state, preamble, original, player, owner.tail, tail, [&] {
        if (firing.status != TargetFiringStatus::recorded || !choice.candidate)
            return;
        auto& candidate = *choice.candidate;
        const auto& evaluation = acquisition_evaluation_for(storage, candidate);
        const auto& records = single ? current.single.records : current.multiple.records;
        std::int32_t final_tick;
        bool accepted = accuracy_valid && selected_command.number == frame.command_number_ac &&
            (selected_command.movement.buttons & (frame.weapon_id_d8 == 64 ? 0x801U : 1U)) &&
            std::all_of(frame.origin_dc.begin(), frame.origin_dc.end(),
                        [](float axis) { return std::isfinite(axis); }) &&
            validate_acquired_shot(candidate, evaluation, frame, records,
                                   owner.post_firing.tick_correction, final_tick) &&
            selected_command.tick == final_tick;
        if (accepted && (hit_first || frame.origin_dc != evaluated_origin || (state.flags & 0x10U))) {
            auto scan = scanner;
            scan.origin = frame.origin_dc;
            const FinalTargetContextBindings final{scan, owner.final_target.current_bone_counter,
                                                    owner.settings_menu, owner.final_target.jobs};
            float chance = 1.0f;
            accepted = scan_detail::wall_path_allows_shot(scan, candidate, evaluation.record,
                std::bit_cast<std::int32_t>(evaluation.settings.words[5]), hit_first);
            if (accepted && (hit_first || ((state.flags & 0x10U) &&
                !(frame.weapon_id_d8 == 64 && (frame.flags & 0x40U)))))
                accepted = evaluate_final_target(frame, state, candidate, evaluation,
                                                  state.flags, final, chance);
            if (hit_first && (!std::isfinite(chance) || chance <= 0.f || chance > 1.f))
                accepted = false;
            if (accepted)
                candidate.primary.chance = chance;
        }
        const auto cancel = [&] {
            selected_command.movement.buttons &= ~1U;
            if (frame.weapon_id_d8 == 64)
                selected_command.movement.buttons &= ~0x800U;
            frame.flags &= ~(0x1000U | 0x20000000U | 0x02000000U);
            state.flags &= ~0x800U;
            owner.preamble.selected_marker = previous_marker;
            owner.preamble.scheduler_flags = previous_scheduler;
            if (logs) logs->draft = {};
        };
        if (!accepted) {
            cancel();
            return;
        }
        if (!publish_committed_shot(state, preamble, storage, candidate, player, continuation,
                                    send_packet == 0))
            cancel();
    });
}
} // namespace skeet::rage
