#include "skeet/lagcomp/command_history_window.hpp"
#include "skeet/lagcomp/history_selection.hpp"
#include "skeet/lagcomp/live_record_attachments.hpp"
#include "skeet/rage/targeting.hpp"
#include "skeet/resolver_runtime/attempts.hpp"
#include "skeet/movement/extrapolation.hpp"
#include "skeet/animation/record_pose_scope.hpp"
#include "skeet/client/command_orchestrator.hpp"
#include <bit>
#include <cmath>
#include <cstring>

namespace skeet::lagcomp {
namespace {
template <class T> T read(const void* object, std::size_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}
std::int32_t subtract(std::int32_t a, std::int32_t b) noexcept {
    return std::bit_cast<std::int32_t>(std::uint32_t(a) - std::uint32_t(b));
}
float distance(const LagRecord& first, const LagRecord& second) noexcept {
    const auto& a = first.header.origin;
    const auto& b = second.header.origin;
    const float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return (y * y + x * x) + z * z;
}
ExtrapolationPlan live_plan(const LagRecordRing& ring, std::uint32_t ordinal, std::uint32_t options,
                            float interval, const client::CommandBudgetBindings& budget) noexcept {
    ExtrapolationPlan result;
    if (!(options & 1u) || ordinal || ring.count < 2)
        return result;
    const auto& newest = ring.at(0);
    const auto& previous = ring.at(1);
    if (newest.header.flags & 0x200u)
        return result;
    if (newest.header.player_flags & 1u) {
        if (previous.header.player_flags & 1u)
            return result;
        const auto weight = read<float>(&newest, 0xFC), rate = read<float>(&newest, 0x104);
        if (weight > 0.0f && (std::bit_cast<std::uint32_t>(rate) & 0x7FFFFFFFu) &&
            time_to_tick(read<float>(&newest, 0x108) / rate, interval) > 1)
            return result;
    }
    const auto* first = &newest;
    const auto* second = &previous;
    if (!(distance(newest, previous) > 4096.0f)) {
        if (ring.count == 2 || (previous.header.flags & 0x200u))
            return result;
        result.inspected_third = true;
        const auto& third = ring.at(2);
        if (!(distance(previous, third) > 4096.0f))
            return result;
        const auto& a = newest.header.velocity;
        const auto& b = previous.header.velocity;
        if (std::sqrt(b[0] * b[0] + b[1] * b[1]) - std::sqrt(a[0] * a[0] + a[1] * a[1]) > 50.0f)
            return result;
        first = &previous;
        second = &third;
    }
    // The native433A13ED query is reached only after all preceding gates.
    const auto limit = client::query_command_budget(budget);
    const auto gap = subtract(first->header.simulation_tick, second->header.simulation_tick);
    result.ticks = limit < 1 ? limit : gap < 1 ? 1 : gap > limit ? limit : gap;
    return result;
}
}
bool select_target_history_record(
    client::CommandFrame& frame, void* player, std::int32_t requested_tick, std::uint32_t options,
    LagRecord& destination, std::uint32_t& output_flags, const HistorySelectionBindings& bindings,
    const animation::BoneRuntime& bones, const MovementExtrapolationLiveBindings& movement,
    const client::CommandBudgetBindings& budget, const LagRecord** selected_source,
    std::int32_t* predicted_ticks, BacktrackRangeAudit* audit,
    const HistorySelectionHint* hint) {
    if (predicted_ticks)
        *predicted_ticks = 0;
    const auto& extrapolation = bindings.extrapolation;
    const auto& entity = extrapolation.preparation.entity;
    if (selected_source)
        *selected_source = nullptr;
    if (audit) {
        audit->selection_attempted = true;
        auto& item = audit->selection;
        item = {};
        item.attempted = true;
        item.requested_tick = requested_tick;
    }
    const auto index = engine::invoke<std::uint32_t>(static_cast<std::byte*>(player) + 8, 10);
    auto* cached = extrapolation.players.get(index);
    if (!cached) {
        if (audit)
            audit->selection.rejection = HistorySelectionReject::no_source;
        return false;
    }
    auto& owner = *cached;
    if (audit)
        audit->selection.newest_tick = owner.history.count ? owner.history.at(0).header.simulation_tick : -1;
    output_flags = 0;
    destination.header.field_00 = 0;
    rage::TargetRecordCopy choice{};
    if (hint) {
        auto* record = owner.history.find(hint->age);
        if (record && record == hint->source && record->header.simulation_tick == hint->tick &&
            record->header.receive_tick == hint->receive_tick &&
            (requested_tick == hint->tick ||
             (!hint->age && requested_tick > hint->tick && (options & 1U))))
            choice = {record, hint->age};
    } else {
        rage::TargetLagRecordHistory traversal{owner.native.cached_origin, owner.history.first,
                                               owner.history.count, owner.history.records};
        choice = rage::find_target_record(traversal, requested_tick, entity.interval);
    }
    if (!choice.source) {
        if (audit) audit->selection.rejection = HistorySelectionReject::no_source;
        return false;
    }
    if (audit) {
        audit->selection.source_found = true;
        audit->selection.source_tick = choice.source->header.simulation_tick;
    }
    const auto generation = owner.history_continuity.generation;
    const auto source_tick = choice.source->header.simulation_tick;
    const auto plan = live_plan(owner.history, choice.ordinal, options, entity.interval, budget);
    const HistoryTickTiming timing{bindings.current_time,
                                   read<float>(&frame, 0x198),
                                   bindings.interpolation,
                                   entity.interval,
                                   bindings.maximum_unlag_ms,
                                   read<std::int32_t>(&frame, 0xD4),
                                   std::bit_cast<std::int32_t>(frame.field_18c),
                                   nullptr, nullptr, nullptr,
                                   bindings.command_tick,
                                   bindings.ping_spike_rewind_ticks};
    const auto command_window = hint ? hint->window : command_history_window(frame, timing);
    const auto window = command_window.ticks;
    if (audit) {
        auto& item = audit->selection;
        item.adaptive = command_window.adaptive;
        item.window_valid = command_window.valid;
        item.arrival_tick = command_window.arrival_tick ? command_window.arrival_tick
            : std::int32_t(std::int64_t(timing.tick_d4) + timing.tick_18c);
        item.window_first = window.first;
        item.window_last = window.last;
        item.window_corrected = window.corrected;
        item.rewind_limit_ticks = command_window.rewind_limit_ticks;
        item.minimum_bt_ticks = command_window.minimum_bt_ticks;
        item.maximum_bt_ticks = command_window.maximum_bt_ticks;
        item.ping_spike_rewind_ticks = command_window.ping_spike_rewind_ticks;
        item.lerp_ticks = command_window.lerp_ticks;
        item.maximum_unlag_ms = timing.maximum_unlag_ms;
        item.tick_d4 = timing.tick_d4;
        item.tick_18c = timing.tick_18c;
        item.command_cap = read<std::int32_t>(&frame, 0x144);
        item.interval = timing.interval;
        item.view_lerp_seconds = timing.latency_198;
        item.interpolation_seconds = timing.interpolation;
        item.correction_seconds = command_window.correction_seconds;
    }
    if (command_window.adaptive && !command_window.accepts_source(
            requested_tick, choice.source->header.simulation_tick,
            owner.history.at(0).header.simulation_tick)) {
        if (audit) audit->selection.rejection = HistorySelectionReject::source_outside_window;
        return false;
    }
    if (owner.history_continuity.generation != generation ||
        owner.history.find(choice.ordinal) != choice.source ||
        choice.source->header.simulation_tick != source_tick ||
        !rage::copy_selected_target_record(choice, hint ? options & ~4U : options, destination, output_flags))
        return false;
    if (hint && (options & 4U) && (destination.header.flags & 0xC0U) == 0xC0U) {
        resolver_runtime::advance_flagged_resolver_attempt(destination, options);
        if (audit) audit->resolver_advanced = true;
    }
    auto effective_tick = requested_tick;
    if (const auto* older = history_interpolation_source(
            owner.history, choice.ordinal, *choice.source, requested_tick, plan.ticks, window)) {
        interpolate_history_record(
            destination, *choice.source, *older,
            float(extrapolation.movement.rework ? window.last : requested_tick) * entity.interval,
            entity.interval, bindings.matrix_scratch, output_flags, bindings.rotation);
        effective_tick = window.last;
    }
    const bool had_alternatives = (choice.source->header.flags & 0x80u) != 0;
    ExtrapolatedAnimationSnapshot extrapolated_animation{};
    if ((options & 1u) && !choice.ordinal && owner.history.count > 1) {
        if (plan.ticks > 0 && !extrapolation.movement.rework) {
            const auto result = model_alternative_history_record(frame, player, owner, destination,
                                                                 plan.ticks, bindings.alternative);
            if (result < 0) {
                if (audit) audit->selection.rejection = HistorySelectionReject::alternative_failed;
                return false;
            }
            if (result > 0 || (owner.native.flags & 0x100u))
                output_flags |= 0x40u;
        } else {
            const auto newest_tick = owner.history.at(0).header.simulation_tick;
            const auto ticks = subtract(effective_tick, newest_tick);
            if (effective_tick > newest_tick && ticks > 0) {
                const auto result = extrapolate_lag_record(player, owner, destination, ticks,
                                                           extrapolation.movement, movement,
                                                           &extrapolated_animation);
                if (result < 0) {
                    if (audit) audit->selection.rejection = HistorySelectionReject::extrapolation_failed;
                    return false;
                }
                if (predicted_ticks && result > 0)
                    *predicted_ticks = result;
                if (result > 0)
                    output_flags |= 0x20u;
            }
        }
    }
    if (output_flags & 0x60u) {
        destination.header.field_00 = 0;
        animation::RecordPoseScope pose(player, destination, bones, extrapolation.movement.rework);
        if (!pose.valid()) {
            if (audit) audit->selection.rejection = HistorySelectionReject::pose_scope_invalid;
            return false;
        }
        build_extrapolated_record_matrices(player, destination, bones,
                                           extrapolation.attachments.scratch);
        if (had_alternatives && !(output_flags & 0x40u)) {
            const auto input = capture_record_hypothesis_input(
                player, owner, destination, entity,
                extrapolated_animation.valid ? &extrapolated_animation : nullptr);
            if (input)
                resolver_runtime::build_pose_candidate_matrices(destination, *input, player, bones,
                                               extrapolation.movement.rework);
        }
    }
    if (extrapolation.movement.rework && !(destination.header.flags & 4U)) {
        if (audit) audit->selection.rejection = HistorySelectionReject::movement_flag_missing;
        return false;
    }
    auto preparation = extrapolation.preparation;
    preparation.current_timing = &timing;
    refresh_record_attachments(extrapolation.players, player, destination, preparation,
                               extrapolation.attachments, bones);
    if (audit) audit->selection.prepared_tick = destination.header.simulation_tick;
    if (command_window.adaptive && !command_window.accepts_pose(
            requested_tick, destination.header.simulation_tick)) {
        if (audit) audit->selection.rejection =
            requested_tick != destination.header.simulation_tick
                ? HistorySelectionReject::prepared_tick_mismatch
                : HistorySelectionReject::prepared_outside_window;
        return false;
    }
    // Predicted poses have no native source address. Retain the checked anchor
    // separately for source lifetime validation, never in the projected record.
    if (hint && (owner.history_continuity.generation != generation ||
                 owner.history.find(choice.ordinal) != choice.source ||
                 choice.source->header.simulation_tick != hint->tick ||
                 choice.source->header.receive_tick != hint->receive_tick))
        return false;
    if (selected_source && (destination.header.field_00 || (hint && (output_flags & 0x20U))))
        *selected_source = choice.source;
    if (audit) {
        audit->selection.accepted = true;
        audit->selection.rejection = HistorySelectionReject::none;
    }
    return true;
}
} //namespace skeet::lagcomp
