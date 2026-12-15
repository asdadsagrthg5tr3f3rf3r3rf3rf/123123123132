#include "skeet/animation/bones.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

namespace skeet::animation {
Matrix3x4 make_local_bone_transform(const RageVector& position, const BoneQuaternion& q) noexcept {
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const double dx = x, dy = y, dz = z, dw = w;
    return {{{float((1.0 - (dy + dy) * dy) - (dz + dz) * dz), (x + x) * y - (w + w) * z,
              (x + x) * z + (w + w) * y, position[0]},
             {float((dx + dx) * dy + (dw + dw) * dz), (1.0f - (x + x) * x) - (z + z) * z,
              (y + y) * z - (w + w) * x, position[1]},
             {float((dx + dx) * dz - (dw + dw) * dy), (w + w) * x + (y + y) * z,
              (1.0f - (x + x) * x) - (y + y) * y, position[2]}}};
}
namespace {
Matrix3x4 concatenate(const Matrix3x4& parent, const Matrix3x4& local) noexcept {
    Matrix3x4 result;
    for (unsigned row = 0; row < 3; ++row)
        for (unsigned column = 0; column < 4; ++column)
            result.rows[row][column] =
                ((parent.rows[row][2] * local.rows[2][column] +
                  parent.rows[row][1] * local.rows[1][column]) +
                 parent.rows[row][0] * local.rows[0][column]) +
                (column == 3 ? parent.rows[row][3] : 0.0f);
    return result;
}
Matrix3x4 root_matrix(const RageVector& angles, const RageVector& origin,
                      const RageTrigonometry& trig) {
    constexpr float radians = 0.01745329238474369f;
    const float sy = trig.sine(angles[1] * radians), cy = trig.cosine(angles[1] * radians);
    const float sp = trig.sine(angles[0] * radians), cp = trig.cosine(angles[0] * radians);
    const float sr = trig.sine(angles[2] * radians), cr = trig.cosine(angles[2] * radians);
    const float crcy = cr * cy, crsy = cr * sy, srcy = sr * cy, srsy = sr * sy;
    return {{{cp * cy, srcy * sp - crsy, crcy * sp + srsy, origin[0]},
             {cp * sy, srsy * sp + crcy, crsy * sp - srcy, origin[1]},
             {-sp, sr * cp, cr * cp, origin[2]}}};
}
}
bool compose_skeleton_bone_transforms(const BoneModelDescription& model, const Matrix3x4& root,
                                      std::span<const RageVector> positions,
                                      std::span<const BoneQuaternion> rotations,
                                      std::int32_t starting_bone, std::uint32_t mask,
                                      std::span<Matrix3x4> output) noexcept {
    const auto count = model.parents.size();
    if (!count || count > maximum_bones || model.flags.size() < count ||
        positions.size() < count || rotations.size() < count || output.size() < count ||
        starting_bone < -1 || starting_bone >= std::int32_t(count))
        return false;

    // Descend by index so each parent is validated before following its link.
    // The mask must cover the entire chain: skipped local poses may be unwritten.
    struct Entry {
        unsigned index;
        float scale;
    };
    std::array<Entry, maximum_bones> traversal;
    unsigned length = 0;
    const bool all = starting_bone == -1;
    auto bone = all ? std::int32_t(count) - 1 : starting_bone;
    while (bone >= 0) {
        const auto i = unsigned(bone);
        const auto parent = model.parents[i];
        if (parent < -1 || parent >= bone)
            return false;
        if (model.flags[i] & mask) {
            if (parent >= 0 && !(model.flags[unsigned(parent)] & mask))
                return false;
            for (float v : positions[i])
                if (!std::isfinite(v))
                    return false;
            float norm = 0.0f;
            for (float v : rotations[i])
                norm += v * v;
            if (!std::isnormal(norm))
                return false;
            // Keep the original arithmetic for unit quaternions. A scaled
            // quaternion would otherwise stretch each child farther from its parent.
            const float scale = std::fabs(norm - 1.0f) <= 4 * std::numeric_limits<float>::epsilon()
                ? 1.0f : 1.0f / std::sqrt(norm);
            traversal[length++] = {i, scale};
        }
        bone = all ? bone - 1 : parent;
    }
    if (!length || (!all && !(model.flags[unsigned(starting_bone)] & mask)))
        return false;
    for (const auto& row : root.rows)
        for (float v : row)
            if (!std::isfinite(v))
                return false;
    while (length) {
        const auto [i, scale] = traversal[--length];
        auto rotation = rotations[i];
        if (scale != 1.0f)
            for (float& component : rotation)
                component *= scale;
        const auto local = make_local_bone_transform(positions[i], rotation);
        const auto parent = model.parents[i];
        output[i] = concatenate(parent == -1 ? root : output[unsigned(parent)], local);
    }
    return true;
}

std::span<Matrix3x4> model_bone_cache(Matrix3x4* data, std::int32_t capacity,
                                     std::int32_t model_count) noexcept {
    if (!data || model_count <= 0 || model_count > capacity || capacity > std::int32_t(maximum_bones))
        return {};
    return {data, std::size_t(model_count)};
}

BoneTranslation translate_cached_bones(std::span<Matrix3x4> bones, RageVector& cached_origin,
                                       const RageVector& origin) noexcept {
    const float x = origin[0] - cached_origin[0];
    const float y = origin[1] - cached_origin[1];
    const float z = origin[2] - cached_origin[2];
    const float distance_squared = (y * y + x * x) + z * z;
    if (bones.empty() || bones.size() > maximum_bones || !std::isfinite(distance_squared))
        return BoneTranslation::invalid;
    if (distance_squared <= 0.0001f)
        return BoneTranslation::unchanged;
    for (auto& bone : bones) {
        bone.rows[0][3] += x;
        bone.rows[1][3] += y;
        bone.rows[2][3] += z;
    }
    cached_origin = origin;
    return BoneTranslation::moved;
}

bool build_bone_matrices(BoneBuildEntityState& state, const BoneModelDescription& model, const BoneMatrixBuildRequest& request,
                         std::span<Matrix3x4> output, const BoneBuildEngineCallbacks& engine,
                         const RageTrigonometry& trig) {
    if (!model.renderable_model || model.model_index == -1 || !model.studio_header ||
        (model.virtual_model_required && !model.virtual_model) || model.parents.empty() ||
        model.parents.size() > maximum_bones || output.size() < model.parents.size() ||
        model.flags.size() < model.parents.size() || !engine.accumulate_pose ||
        !trig.sine || !trig.cosine)
        return false;
    const auto saved = state;
    state.interpolation_flags |= 2;
    state.animation_frame = 0;
    state.effects |= 8;
    state.setup_flags = request.options | 4;
    std::uint32_t owner_flags = 0;
    std::uintptr_t ik_owner = 0;
    if (state.owner_setup_flags) {
        owner_flags = *state.owner_setup_flags;
        *state.owner_setup_flags = state.setup_flags;
    }
    if (state.ik_owner_slot) {
        ik_owner = *state.ik_owner_slot;
        *state.ik_owner_slot = state.ik_owner;
    }
    state.ik_mask = request.options & 2 ? 0x300u : 0xffffffffu;
    if (state.layer_count > 12)
        state.last_layer_weight = 0.0f;
    state.angles[0] = state.angles[1] = request.angles;
    state.origins[0] = state.origins[1] = request.origin;
    state.entity_flags = (state.entity_flags & 0xffff07ffu) | 8;
    std::array<RageVector, maximum_bones> positions{};
    std::array<BoneQuaternion, maximum_bones> rotations{};
    engine.accumulate_pose(engine.context, state, model, positions, rotations, request.time,
                           request.mask);
    state.entity_flags &= ~8u;
    const bool built = compose_skeleton_bone_transforms(
        model, root_matrix(request.angles, request.origin, trig), positions, rotations,
        request.starting_bone, request.mask, output);
    if (built && request.attachments && engine.update_attachments && (request.mask & 0xfff00u)) {
        const auto readable = state.readable_bones, writable = state.writable_bones;
        state.readable_bones = state.writable_bones = 0xfff00;
        engine.update_attachments(engine.context, state, output, request.mask);
        state.writable_bones = writable;
        state.readable_bones = readable;
    }
    if (saved.ik_owner_slot)
        *saved.ik_owner_slot = ik_owner;
    if (saved.owner_setup_flags)
        *saved.owner_setup_flags = owner_flags;
    state.entity_flags = saved.entity_flags;
    state.angles = saved.angles;
    state.origins = saved.origins;
    if (saved.layer_count > 12)
        state.last_layer_weight = saved.last_layer_weight;
    state.ik_mask = saved.ik_mask;
    state.setup_flags = saved.setup_flags;
    state.effects = saved.effects;
    state.animation_frame = saved.animation_frame;
    state.interpolation_flags = saved.interpolation_flags;
    return built;
}
namespace {
std::span<const std::uint32_t> checked_hitbox_bones(std::span<const std::uint32_t> hitbox_bones,
                                                  std::size_t hitbox_count,
                                                  std::size_t bone_count) noexcept {
    const auto count = std::min(std::tuple_size_v<HitboxMatrices>, hitbox_bones.size());
    const auto indices = hitbox_bones.first(count);
    if (count > hitbox_count || std::ranges::any_of(indices, [bone_count](std::uint32_t bone) {
            return bone >= bone_count;
        }))
        return {};
    return indices;
}
}
std::int32_t select_hitbox_bone_matrices(std::span<const std::uint32_t> hitbox_bones,
                                         std::span<const Matrix3x4> bones,
                                         std::span<Matrix3x4> hitboxes) noexcept {
    const auto indices = checked_hitbox_bones(hitbox_bones, hitboxes.size(), bones.size());
    for (std::size_t i = 0; i < indices.size(); ++i)
        hitboxes[i] = bones[indices[i]];
    return std::int32_t(indices.size());
}
std::int32_t select_hitbox_bone_matrices(const BoneModelDescription& model, std::span<const Matrix3x4> bones,
                                         std::span<Matrix3x4> hitboxes) noexcept {
    if (!model.studio_header)
        return 0;
    return select_hitbox_bone_matrices(model.hitbox_bones, bones, hitboxes);
}
std::int32_t scatter_hitbox_bone_matrices(std::span<const std::uint32_t> hitbox_bones,
                                          std::span<const Matrix3x4> hitboxes,
                                          std::span<Matrix3x4> bones) noexcept {
    const auto indices = checked_hitbox_bones(hitbox_bones, hitboxes.size(), bones.size());
    for (std::size_t i = 0; i < indices.size(); ++i)
        bones[indices[i]] = hitboxes[i];
    return std::int32_t(indices.size());
}
std::int32_t build_resolver_hitbox_matrices(BoneBuildEntityState& state, const BoneModelDescription& model,
                                            const RageVector& origin, float yaw,
                                            std::span<Matrix3x4> hitboxes, const BoneBuildEngineCallbacks& engine,
                                            const RageTrigonometry& trig) {
    std::array<Matrix3x4, maximum_bones> bones;
    if (model.parents.size() > bones.size())
        return 0;
    if (!build_bone_matrices(state, model, {{0.0f, yaw, 0.0f}, origin, 0.0f, 0x80300, -1, 0, false},
                             bones, engine, trig))
        return 0;
    return select_hitbox_bone_matrices(model, std::span{bones}.first(model.parents.size()), hitboxes);
}
} // namespace skeet::animation
