#include "skeet/rage/hit_priority.hpp"
#include "skeet/rage/reliable_records.hpp"
#include "skeet/rage/targeting_acquired.hpp"
#include "skeet/rage/final_target_context.hpp"
#include "skeet/rage/preamble.hpp"
#include "scanning_detail.hpp"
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
        auto comparison = bindings;
        comparison.comparing_records = true;
        const auto tick = [&](const TargetCandidate& source) {
            return acquisition_evaluation_for(storage, source).requested_tick;
        };
        const auto evaluate = [&](TargetCandidate& trial, const TargetCandidate& source) {
            const auto& evaluation = acquisition_evaluation_for(storage, source);
            const auto minimum = std::bit_cast<std::int32_t>(evaluation.settings.words[5]);
            std::int32_t command_tick;
            if (!validate_acquired_shot(trial, evaluation, frame, records, tick_correction, command_tick) ||
                !scan_detail::wall_path_allows_shot(bindings.scan, trial, evaluation.record, minimum, true))
                return false;
            auto flags = state.flags;
            return evaluate_final_target(frame, state, trial, evaluation, flags, comparison,
                                         trial.primary.chance);
        };
        if (batch.count)
            if (auto* winner = best_record_hit(batch, tick, evaluate)) return {winner, 0};
        while (next_record_batch(batch, storage, frame, state, records, tick_correction))
            if (auto* winner = best_record_hit(batch, tick, evaluate)) return {winner, 0};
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
