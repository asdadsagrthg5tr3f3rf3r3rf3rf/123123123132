#include "skeet/resolver_runtime/next_attempt.hpp"
#include "skeet/engine/interface_call.hpp"
#include "skeet/resolver_runtime/build_validation.hpp"
#include "skeet/resolver_runtime/variant_index.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace skeet::resolver_runtime {

bool intersects_hypothesis(const RageRay& ray, std::span<const void* const> descriptors,
                           const HitboxMatrices& matrices, const RageBoxClipper& engine) {
    if (descriptors.size() > matrices.size())
        return false;
    for (std::size_t index = 0; index < descriptors.size(); ++index)
        if (descriptors[index] == nullptr || !valid_hitbox_matrix(matrices[index]))
            return false;

    RageTrace trace;
    for (std::size_t index = 0; index < descriptors.size(); ++index) {
        RageScanHitbox hitbox{};
        hitbox.engine_hitbox = descriptors[index];
        hitbox.transform = matrices[index];
        if (engine.clip(engine.context, ray, hitbox, trace) >= 0)
            return true;
    }
    return false;
}

std::optional<float> saved_head_displacement(const AttemptShot& shot, std::uint8_t attempt) noexcept {
    const auto index = variant_index(shot.record.header, attempt);
    if (index < 0 || shot.head_index < 0 || std::size_t(shot.head_index) >= shot.record.matrices.size())
        return {};
    const auto& from = shot.record.matrices[shot.head_index];
    const auto& to = shot.record.alternatives[index].matrices[shot.head_index];
    if (!valid_hitbox_matrix(from) || !valid_hitbox_matrix(to)) return {};
    RageVector shift{};
    for (unsigned axis = 0; axis < 3; ++axis) {
        shift[axis] = to.rows[axis][3] - from.rows[axis][3];
        for (unsigned column = 0; column < 3; ++column)
            shift[axis] += (to.rows[axis][column] - from.rows[axis][column]) * shot.local_head_center[column];
    }
    const float distance = std::hypot(shift[0], shift[1], shift[2]);
    return std::isfinite(distance) ? std::optional<float>(distance) : std::nullopt;
}

namespace {
bool can_clip(const AttemptShot& shot, bool enabled, const RageVector* start, const RageVector* direction) {
    return enabled && start && direction && (shot.record.header.flags & 0x80u) &&
           !(shot.shot_flags & 0x28u) && !(shot.prefix_flags & 0x1eu);
}

std::uint8_t choose_variant(const AttemptOwner& owner, const AttemptShot& shot, float now,
                            const RageVector* start, const RageVector* direction,
                            std::span<const void* const> descriptors, const RageBoxClipper& clipper) {
    const auto& header = shot.record.header;
    const auto previous = header.resolver_mode;
    const unsigned step = header.resolver_index == 3 && previous % 3 == 1 &&
        std::fabs(now - owner.previous_selection_time) > 10.f ? 2 : 1;
    const auto first = std::uint8_t((previous + step) % 3);
    if (!(header.flags & 0x80u)) return first;
    RageRay ray{};
    const bool trace = !descriptors.empty() && clipper.clip && start && direction &&
        std::none_of(descriptors.begin(), descriptors.end(), [](const void* box) { return !box; });
    if (trace) {
        ray.start = *start;
        for (unsigned i = 0; i < 3; ++i) ray.delta[i] = (*direction)[i] * shot.distance;
    }
    auto best = previous;
    int best_rank = -1;
    for (const auto candidate : {first, std::uint8_t((previous + 3 - step) % 3)}) {
        const auto index = variant_index(header, candidate);
        if (index < 0) continue;
        if (shot.saved_rays && !(shot.saved_rays->valid & (1u << candidate))) continue;
        const auto& matrices = shot.record.alternatives[index].matrices;
        if (!std::all_of(matrices.begin(), matrices.begin() + std::max<std::size_t>(1, descriptors.size()),
                         valid_hitbox_matrix)) continue;
        if (shot.head_index >= 0) {
            const auto displacement = saved_head_displacement(shot, candidate);
            if (!displacement || *displacement <= 0.01f) continue;
        }
        const int rank = shot.saved_rays ? bool(shot.saved_rays->missed & (1u << candidate))
                                         : trace && !intersects_hypothesis(ray, descriptors, matrices, clipper);
        if (rank > best_rank || (rank == best_rank && shot.scores[candidate] > shot.scores[best % 3])) {
            best = candidate;
            best_rank = rank;
        }
    }
    return best;
}
}

std::uint8_t choose_next_resolver_attempt(const AttemptOwner& owner, const AttemptShot& shot,
                                 float current_time, bool geometry_enabled, const RageVector* start,
                                 const RageVector* direction, const AttemptEngine& engine) {
    const auto mode = shot.record.header.resolver_index;
    if (mode == 0) {
        const float elapsed = current_time - owner.previous_pose_time;
        if (owner.previous_pose_time > 0 && elapsed >= 0 && elapsed < 0.5f) {
            auto* target = engine.lookup_handle(engine.context, shot.target_handle);
            if (target && target->animation_adjustment && target->studio_model) {
                const float value = *target->animation_adjustment + engine.convert_pose_parameter(
                    engine.context, target->studio_model, 11, target->body_pose_parameter);
                if (std::isfinite(value)) *target->animation_adjustment = value;
            }
        }
        return shot.record.header.resolver_mode;
    }
    std::span<const void* const> boxes;
    if (!shot.saved_rays && can_clip(shot, geometry_enabled, start, direction)) {
        auto* target = engine.lookup_handle(engine.context, shot.target_handle);
        if (target && !target->hidden && target->studio_model && target->hitbox_set &&
            target->hitbox_count <= target->hitboxes.size())
            boxes = std::span{target->hitboxes}.first(target->hitbox_count);
    }
    return choose_variant(owner, shot, current_time, start, direction, boxes, engine.clipper);
}

namespace {
template <class T> T field(const void* object, std::ptrdiff_t at) {
    T result;
    std::memcpy(&result, static_cast<const std::byte*>(object) + at, sizeof result);
    return result;
}
}
std::uint8_t choose_next_resolver_attempt(const AttemptOwner& owner, const AttemptShot& shot, float current_time,
                                 bool geometry_enabled, const RageVector* start,
                                 const RageVector* direction, const RawAttemptEngine& source) {
    if (shot.record.header.resolver_index == 0) {
        const float elapsed = current_time - owner.previous_pose_time;
        if (owner.previous_pose_time > 0 && elapsed >= 0 && elapsed < 0.5f) {
            auto* target = engine::invoke<void*>(source.entity_list, 3, shot.target_handle);
            if (target) {
                auto* animation = field<std::byte*>(target, source.animation_state);
                const auto* wrapper = field<const void*>(target, source.studio_wrapper);
                if (animation && wrapper && field<const void*>(wrapper, 0)) {
                    const float value = field<float>(animation, 0x80) + source.pose.convert(
                        wrapper, 11, field<float>(target, source.pose_parameters + 44));
                    if (std::isfinite(value)) std::memcpy(animation + 0x80, &value, sizeof value);
                }
            }
        }
        return shot.record.header.resolver_mode;
    }
    std::array<const void*, std::tuple_size_v<HitboxMatrices>> descriptors{};
    std::size_t count = 0;
    if (!shot.saved_rays && can_clip(shot, geometry_enabled, start, direction)) {
        auto* target = engine::invoke<void*>(source.entity_list, 3, shot.target_handle);
        if (target && !field<std::uint8_t>(target, source.hidden)) {
            const auto* wrapper = field<const std::byte*>(target, source.studio_wrapper);
            const auto* header = wrapper ? field<const std::byte*>(wrapper, 0) : nullptr;
            const auto set_index = field<std::int32_t>(target, source.hitbox_set);
            if (header && set_index >= 0 && set_index < field<std::int32_t>(header, 0xac)) {
                const auto* set = header + field<std::int32_t>(header, 0xb0) + std::ptrdiff_t(set_index) * 12;
                const auto size = field<std::uint32_t>(set, 4);
                const auto offset = field<std::int32_t>(set, 8);
                if (size <= descriptors.size() && offset >= 12) {
                    count = size;
                    for (std::size_t i = 0; i < count; ++i) descriptors[i] = set + offset + i * 0x44;
                }
            }
        }
    }
    return choose_variant(owner, shot, current_time, start, direction,
                          std::span{descriptors}.first(count), source.clipper);
}

std::uint8_t choose_next_resolver_attempt(const AttemptOwner& owner, const AttemptShot& shot,
                                 float current_time, bool geometry_enabled, const RageVector* start,
                                 const RageVector* direction, const AttemptEngineBinding& source) {
    return std::visit(
        [&](auto selected) {
            return choose_next_resolver_attempt(owner, shot, current_time, geometry_enabled, start,
                                       direction, selected.get());
        },
        source.source());
}

} // namespace skeet::resolver_runtime
