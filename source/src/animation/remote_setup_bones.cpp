#include "skeet/animation/remote_setup_bones.hpp"
#include "skeet/animation/remote_animation_preparation.hpp"
#include "skeet/script/stack_diagnostics.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <xmmintrin.h>

namespace skeet::animation {
namespace {
RemoteSetupBonesRuntime* active_runtime;
template <class T> T read(const void* object, std::ptrdiff_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}
template <class T> void write(void* object, std::ptrdiff_t offset, const T& value) noexcept {
    std::memcpy(static_cast<std::byte*>(object) + offset, &value, sizeof value);
}
void copy_bones(Matrix3x4* destination, const Matrix3x4* source, std::int32_t count) noexcept {
    // All three 16-byte rows are loaded before the first store for each bone.
    // A whole-range memcpy/memmove would change native overlap behavior.
    for (std::int32_t i = 0; i < count; ++i) {
        const auto first = _mm_loadu_ps(source[i].rows[0]);
        const auto second = _mm_loadu_ps(source[i].rows[1]);
        const auto third = _mm_loadu_ps(source[i].rows[2]);
        _mm_storeu_ps(destination[i].rows[0], first);
        _mm_storeu_ps(destination[i].rows[1], second);
        _mm_storeu_ps(destination[i].rows[2], third);
    }
}
}

std::uint8_t& native_remote_bone_thread_guard() noexcept {
    thread_local std::uint8_t guard = 0;
    return guard;
}

void RemoteSetupBonesRuntime::refresh_attachments(void* player) const {
    const auto& b = bindings;
    if (!b.update_attachments)
        return;
    const auto flags = b.bones.fields.entity_flags_83a6cf2b;
    const auto saved_flags = read<std::uint32_t>(player, flags);
    write(player, flags, saved_flags | 8u);
    const auto saved_time = read<std::uint32_t>(&b.frame_time, 0);
    write(&b.frame_time, 0, std::uint32_t(0));
    const auto update = b.update_attachments;
    auto* wrapper = read<void*>(player, b.bones.fields.studio_wrapper_32e4daf1);
    if (wrapper && !read<void*>(wrapper, 0))
        wrapper = nullptr;
    update(player, wrapper);
    auto handle = read<std::uint32_t>(player, b.fields.transform_guard_49d93e62 - 0x14);
    while (handle != UINT32_MAX) {
        auto* linked = engine::invoke<void*>(b.bones.entity_list, 4, handle);
        if (!linked)
            break;
        write(linked, flags, read<std::uint32_t>(linked, flags) | 0x800u);
        engine::invoke<void>(linked, 10);
        handle = read<std::uint32_t>(linked, b.fields.transform_guard_49d93e62 - 0x10);
    }
    write(player, flags, saved_flags);
    write(&b.frame_time, 0, saved_time);
}

bool RemoteSetupBonesRuntime::setup_bones(void* renderable, Matrix3x4* output, std::int32_t maximum,
                                          std::uint32_t mask, float /*time*/) {
    const auto& b = bindings;
    if (!renderable)
        return false;
    auto* player = static_cast<std::byte*>(renderable) - 4;
    if (read<std::int32_t>(player, b.bones.fields.model_index_a25d8271) == -1)
        return false;
    const auto* wrapper = read<const void*>(player, b.bones.fields.studio_wrapper_32e4daf1);
    if (!wrapper)
        return false;
    const auto* header = read<const void*>(wrapper, 0);
    if (!header)
        return false;
    if (read<std::int32_t>(header, 0x150) && !read<const void*>(wrapper, 4))
        return false;
    if (b.prepare_on_engine_thread) {
        const auto predicate = b.on_engine_thread;
        if (predicate && predicate())
            b.prepare_on_engine_thread(player);
    }
    if (!output && maximum == -1 && mask == 0x200u)
        return (read<std::uint32_t>(player, b.bones.fields.bone_accessor_54783141 + 8) & 0x200u) !=
               0;

    const auto index = engine::invoke<std::uint32_t>(player + 8, 10);
    auto* owner = b.players.get(index);
    if (!owner)
        return false;
    auto& state = owner->native;
    const auto current_cache = [&]() -> std::span<Matrix3x4> {
        if (read<const void*>(player, b.bones.fields.studio_wrapper_32e4daf1) != wrapper ||
            read<const void*>(wrapper, 0) != header)
            return {};
        return model_bone_cache(read<Matrix3x4*>(player, b.fields.bone_cache_17978090),
                                read<std::int32_t>(player, b.fields.bone_cache_17978090 + 0xC),
                                read<std::int32_t>(header, 0x9C));
    };
    const auto invalidate = [&]() {
        write(&state, 0xE0, std::int32_t(-1));
        return false;
    };
    const auto requested_frame = read<std::int32_t>(&state, 0x168);
    const auto cached_frame = read<std::int32_t>(&state, 0xE0);
    const bool pose_stale = cached_frame == -1 || cached_frame != requested_frame;
    auto& guard = b.thread_guard();
    struct BuildGuard {
        std::uint8_t& flag;
        explicit BuildGuard(std::uint8_t& value) : flag(value) { flag = 1; }
        ~BuildGuard() { flag = 0; }
    };
    if (pose_stale) {
        if (guard)
            return false;
        BuildGuard building(guard);
        b.preparation.prepare(player);
        const auto cache = current_cache();
        if (cache.empty())
            return invalidate();
        auto* bones = cache.data();
        auto* pitch = player + b.fields.view_angles_e23a9be1;
        const auto eye_angles = owner->has_published_eye_angles
            ? owner->published_eye_angles
            : RageVector{read<float>(&state, 0x1A8), read<float>(&state, 0x1AC), 0.0f};
        if (!std::isfinite(eye_angles[0]) || !std::isfinite(eye_angles[1]))
            return invalidate();
        const auto saved_pitch = read<std::uint32_t>(pitch, 0);
        const auto saved_yaw = read<std::uint32_t>(pitch, 4);
        write(pitch, 0, eye_angles[0]);
        write(pitch, 4, eye_angles[1]);
        const auto options = read<std::uint32_t>(player, b.bones.fields.setup_flags_bb78dc43);
        const auto angles = *engine::invoke<RageVector*>(renderable, 2);
        const auto build_origin = *engine::invoke<RageVector*>(renderable, 1);
        const BoneMatrixBuildRequest request{angles, build_origin, 0.0f, 0xFFF00u, -1, options, true};
        const auto* layer_descriptor = player + b.bones.fields.animation_layers_b538bba5;
        auto* live_layers = read<void*>(layer_descriptor, 0);
        const auto layer_count = read<std::int32_t>(layer_descriptor, 0xC);
        auto* live_poses = reinterpret_cast<float*>(player + b.bones.fields.pose_parameters);
        lagcomp::AnimationState saved_animation;
        const bool use_snapshot = owner->has_published_eye_angles &&
            owner->published_visual_animation.layer_count == layer_count &&
            (layer_count == 0 || live_layers);
        if (use_snapshot) {
            lagcomp::capture_animation(saved_animation, live_layers, layer_count, live_poses);
            lagcomp::restore_animation(owner->published_visual_animation,
                                      live_layers, layer_count, live_poses);
        }
        std::int32_t bone_count = 0;
        const bool succeeded = b.bones.build_bone_matrices(player, request, cache, &bone_count);
        // An engine callback may replace the vector during accumulation.
        const bool same_layers = read<void*>(layer_descriptor, 0) == live_layers &&
                                 read<std::int32_t>(layer_descriptor, 0xC) == layer_count;
        if (use_snapshot)
            lagcomp::restore_animation(saved_animation, same_layers ? live_layers : nullptr,
                                       layer_count, live_poses);
        write(pitch, 4, saved_yaw);
        write(pitch, 0, saved_pitch);
        const auto after = current_cache();
        if (!succeeded || !same_layers || after.data() != bones || after.size() != cache.size() ||
            bone_count != std::int32_t(cache.size()) ||
            read<std::int32_t>(&state, 0x168) != requested_frame)
            return invalidate();
        if (script::diagnostics::animation_enabled()) {
            char trace[384];
            std::snprintf(trace, sizeof trace,
                "id=%u requested=%d cached=%d eye=%.3f root=%.3f bone0=%.4f,%.4f,%.4f origin=%.3f,%.3f,%.3f snapshot=%d",
                index, requested_frame, cached_frame, double(eye_angles[1]),
                double(angles[1]), double(bones[0].rows[0][0]),
                double(bones[0].rows[1][0]), double(bones[0].rows[2][0]),
                double(build_origin[0]), double(build_origin[1]), double(build_origin[2]),
                int(use_snapshot));
            script::diagnostics::animation("bones", trace);
        }
        // Publish the exact origin used for this pose before attachment callbacks
        // can request it recursively. An earlier origin sample can be stale.
        write(&state, 0xD4, build_origin);
        write(&state, 0xE0, requested_frame);
        write(player, b.bones.fields.bone_accessor_54783141 + 8, 0xFFF00u);
        write(player, b.bones.fields.bone_accessor_54783141 + 0xC, 0xFFF00u);
        if (b.current_bone_counter)
            write(player, b.fields.recent_bone_counter_2b554ad0, *b.current_bone_counter);
        refresh_attachments(player);
    } else if (!guard) {
        BuildGuard translating(guard);
        // Render interpolation may move the entity without advancing the bone counter.
        const auto origin = *engine::invoke<RageVector*>(renderable, 1);
        auto cached_origin = read<RageVector>(&state, 0xD4);
        const auto translation = translate_cached_bones(current_cache(), cached_origin, origin);
        if (translation == BoneTranslation::invalid)
            return invalidate();
        if (b.current_bone_counter)
            write(player, b.fields.recent_bone_counter_2b554ad0, *b.current_bone_counter);
        if (translation == BoneTranslation::moved) {
            write(&state, 0xD4, cached_origin);
            refresh_attachments(player);
        }
    }
    const auto cache = current_cache();
    if (cache.empty() || read<std::int32_t>(&state, 0xE0) != requested_frame ||
        read<std::int32_t>(&state, 0x168) != requested_frame)
        return invalidate();
    if (output) {
        if (maximum < std::int32_t(cache.size()))
            return false;
        copy_bones(output, cache.data(), std::int32_t(cache.size()));
    }
    return true;
}

#if defined(_M_IX86) || defined(__i386__)
#define SKEET_REMOTE_BONES_ENTRY __fastcall
#else
#define SKEET_REMOTE_BONES_ENTRY
#endif
namespace {
bool SKEET_REMOTE_BONES_ENTRY setup_bones_entry(void* renderable, void*, Matrix3x4* output,
                                                std::int32_t maximum, std::uint32_t mask,
                                                float time) {
    return active_runtime->setup_bones(renderable, output, maximum, mask, time);
}
}
void RemoteSetupBonesRuntime::bind(engine::VtableHookMetadata& descriptor) noexcept {
    active_runtime = this;
    descriptor.replacement_table[13] = source_entry();
}
void* RemoteSetupBonesRuntime::source_entry() noexcept {
    return reinterpret_cast<void*>(&setup_bones_entry);
}
#undef SKEET_REMOTE_BONES_ENTRY
} // namespace skeet::animation
