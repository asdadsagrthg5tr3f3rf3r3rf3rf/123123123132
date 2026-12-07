// ЧИТАЕМАЯ ВЕРСИЯ: Тот же выбор кандидата, но для полного LagRecord с бинарно-ориентированным layout.
// НЕ переставлять поля ради удобства: здесь есть привязки к сохранённой записи.

#include "skeet/resolver_runtime/attempts.hpp"
#include "skeet/lagcomp/records.hpp"
#include "skeet/resolver_runtime/variant_index.hpp"
#include <bit>
#include <cmath>

namespace skeet::resolver_runtime {

void select_variant(lagcomp::LagRecord& record, std::uint8_t attempt) noexcept {
    auto& header = record.header;
    const auto index = variant_index(header, attempt);
    if (index < 0) return;
    const auto& variant = record.alternatives[index];
    float pose = (std::bit_cast<float>(variant.state[1]) - -60.0f) / 120.0f + 0.0f;
    pose = pose > 0.0f ? pose : 0.0f;
    pose = pose < 1.0f ? pose : 1.0f;
    record.animation.pose_parameters[11] = pose;
    header.animation_yaw = std::bit_cast<float>(variant.state[0]);
    copy_hitbox_matrices(variant.matrices, record.matrices);
    header.resolver_mode = attempt;
}

void advance_flagged_resolver_attempt(lagcomp::LagRecord& record, std::uint32_t options) noexcept {
    if ((options & 4U) != 0 && (record.header.flags & 0xc0U) == 0xc0U) {
        record.header.flags &= ~0x40U;
        select_variant(record, static_cast<std::uint8_t>(record.header.resolver_mode + 1U));
    }
}

std::uint32_t propagate_attempt_through_history(LagRecordHistory& history, std::uint8_t mode,
                                std::uint8_t previous_attempt, std::uint8_t new_attempt,
                                bool mark_corrected) noexcept {
    if (previous_attempt == new_attempt || history.count > history.records.size())
        return 0;
    std::uint32_t processed = 0;
    const lagcomp::LagRecord* newer = nullptr;
    for (std::uint32_t index = 0; index != history.count; ++index) {
        auto* entry = history.records[(history.first + index) & 31U];
        if (!entry)
            break;
        auto& record = *entry;
        auto& header = record.header;
        if (!(header.flags & 0x80U) || (header.flags & 0x22U) != 0 || header.resolver_index != mode ||
            header.resolver_mode != previous_attempt)
            break;
        bool finite = true;
        for (float axis : header.origin)
            finite = finite && std::isfinite(axis);
        if (!finite)
            break;
        if (newer) {
            if (header.simulation_tick >= newer->header.simulation_tick)
                break;
            double squared = 0;
            for (unsigned axis = 0; axis < 3; ++axis) {
                const double delta = double(header.origin[axis]) - newer->header.origin[axis];
                squared += delta * delta;
            }
            if (squared > 4096.0)
                break;
        }
        select_variant(record, new_attempt);
        header.flags &= ~0x40U;
        if (mark_corrected) header.flags |= 2U;
        ++processed;
        if ((header.flags & 0x200U) != 0)
            break;
        newer = &record;
    }
    return processed;
}

void apply_feedback(LagRecordHistory& history, lagcomp::LagRecord& source,
                    std::uint8_t previous_attempt, std::uint8_t new_attempt) noexcept {
    propagate_attempt_through_history(history, source.header.resolver_index, previous_attempt, new_attempt);
    source.header.flags |= 2U;
}

void publish_feedback(ResolverAttemptState& state, LagRecordHistory& history, lagcomp::LagRecord& source,
                      std::uint8_t previous_attempt, std::uint8_t new_attempt) noexcept {
    const auto mode = source.header.resolver_index;
    state.attempt_by_mode[mode] = new_attempt;
    state.status = 1;
    if (mode == 1)
        state.attempt_by_mode[2] = new_attempt;
    else if (mode == 2)
        state.attempt_by_mode[1] = new_attempt;
    apply_feedback(history, source, previous_attempt, new_attempt);
}

} // namespace skeet::resolver_runtime
