#include "skeet/rage/hit_priority.hpp"
#include "skeet/rage/reliable_records.hpp"
#include "skeet/rage/targeting_acquired.hpp"
#include "skeet/rage/final_target_context.hpp"
#include "skeet/rage/preamble.hpp"
#include "scanning_detail.hpp"
#include "skeet/engine/interface_call.hpp"
#include <bit>

namespace skeet::rage {
const AcquisitionEvaluation& acquisition_evaluation_for(const AcquisitionStorage& storage,
                                                        const TargetCandidate& candidate) noexcept {
    const auto slot = &candidate - storage.candidates.data();
    return storage.evaluations[std::size_t(slot)];
}
TargetShotChoice select_acquired_target_for_shot(TargetBatch& batch, AcquisitionStorage& storage,
                                                 client::CommandFrame& frame, PreambleState& state,
                                                 const FinalTargetContextBindings& bindings,
                                                 const AcquisitionRecordBindings& records,
                                                 float tick_correction) {
    auto& context_flags = state.flags;
    if (use_hit_priority(frame)) {
        lagcomp::HistoryProfileScope profile(lagcomp::HistoryStage::record_search);
        auto scan = bindings.scan;
        const FinalTargetContextBindings comparison{scan, bindings.current_bone_counter,
            bindings.settings_menu, bindings.jobs, bindings.samples, true};
        const auto tick = [&](const TargetCandidate& source) {
            return acquisition_evaluation_for(storage, source).requested_tick;
        };
        const auto evaluate = [&](TargetCandidate& trial, const TargetCandidate& source) {
            const auto& evaluation = acquisition_evaluation_for(storage, source);
            auto& result = storage.scan_buffers.results[source.entity_index & 63U];
            if (result.stale) return false;
            std::int32_t command_tick;
            if (!validate_acquired_shot(trial, evaluation, frame, records, tick_correction, command_tick)) {
                result.stale = true;
                ++result.failures.record;
                return false;
            }
            scan.comparison = result.owner ? &result : nullptr;
            const auto minimum = std::bit_cast<std::int32_t>(evaluation.settings.words[5]);
            if (!scan_detail::wall_path_allows_shot(scan, trial, evaluation.record, minimum, true)) {
                ++result.failures.path;
                return false;
            }
            auto flags = state.flags;
            if (!evaluate_final_target(frame, state, trial, evaluation, flags, comparison,
                                       trial.primary.chance) || !viable_hit(trial.primary, 0.f)) {
                ++result.failures.final_check;
                return false;
            }
            return true;
        };
        const auto try_batch = [&]() -> TargetCandidate* {
            if (auto* winner = best_record_hit(batch, tick, evaluate)) return winner;
            for (std::size_t i = 0; i < batch.count; ++i) {
                auto& candidate = *batch.candidates[i];
                auto& result = storage.scan_buffers.results[candidate.entity_index & 63U];
                auto& evaluation = storage.evaluations[std::size_t(&candidate - storage.candidates.data())];
                if (!result.matches(evaluation.record, result.target) ||
                    (result.deferred.empty() && result.accepted.size() <= 3)) continue;
                if (!result.deferred.empty()) {
                    auto* current = engine::invoke<void*>(scan.targeting.entity_list, 3, candidate.entity_index);
                    std::int32_t command_tick;
                    if (!result.matches(evaluation.record, current) ||
                        !validate_acquired_shot(candidate, evaluation, frame, records, tick_correction, command_tick) ||
                        !scan_detail::same_scan_model(current, scan.model_offsets, result)) {
                        ++result.failures.record;
                        continue;
                    }
                    scan_detail::scan_deferred_points(scan, result, candidate, evaluation.record,
                                                      evaluation.ballistic_evaluations);
                }
                if (!try_reserve_points(candidate, result.accepted, result.policy.minimum_chance,
                                        evaluate)) continue;
                result.reserve_used = true;
                std::swap(batch.candidates[0], batch.candidates[i]);
                return &candidate;
            }
            return nullptr;
        };
        if (batch.count)
            if (auto* winner = try_batch()) return {winner, 0};
        while (next_record_batch(batch, storage, frame, state, records, tick_correction))
            if (auto* winner = try_batch()) return {winner, 0};
        return {};
    }
    const bool check_hitchance = (context_flags & 0x10U) &&
                                 !(frame.weapon_id_d8 == 64 && (frame.flags & 0x40U));
    for (std::size_t ordinal = 0; ordinal != batch.count; ++ordinal) {
        auto& candidate = *batch.candidates[ordinal];
        float chance = 1.0f;
        const auto& evaluation = acquisition_evaluation_for(storage, candidate);
        const auto evaluate = [&] {
            chance = 1.0f;
            const auto minimum_damage = std::bit_cast<std::int32_t>(evaluation.settings.words[5]);
            return scan_detail::wall_path_allows_shot(bindings.scan, candidate, evaluation.record,
                                                       minimum_damage) &&
                   (!check_hitchance || evaluate_final_target(frame, state, candidate, evaluation,
                                                               context_flags, bindings, chance));
        };
        if (!evaluate()) {
            if (!(frame.flags & 0x400U) || !(candidate.flags & 8U))
                continue;
            candidate.flags &= ~8U;
            candidate.primary = candidate.alternate_first;
            if (!evaluate()) {
                if (!(candidate.flags & 0x10U))
                    continue;
                candidate.flags &= ~0x10U;
                candidate.primary = candidate.alternate_second;
                if (!evaluate())
                    continue;
            }
        }
        // Stack2C starts at +0.0 and stack90 at0.5; neither is rewritten
        // between the complete main entry and the selection loop.
        const float effective = (candidate.primary.flags & 0x20U) ? chance * 0.5f : chance;
        if (!(0.0f >= effective)) {
            candidate.primary.chance = chance;
            return {&candidate, ordinal};
        }
    }
    return {};
}
} // namespace skeet::rage
