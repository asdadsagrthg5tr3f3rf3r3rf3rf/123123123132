#include "skeet/animation/bones.hpp"
#include "skeet/animation/entity_update.hpp"
#include "skeet/animation/layer_state.hpp"
#include "skeet/animation/remote_update_policy.hpp"
#include "skeet/animation/state_copy.hpp"
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

using namespace skeet;
using namespace skeet::animation;

namespace {
constexpr float nan_value = std::numeric_limits<float>::quiet_NaN();
using State = std::array<std::byte, copied_animation_state_size>;

void timing() {
    assert(remote_animation_update_needed(true, true, 0, 10, 10));
    assert(!remote_animation_update_needed(true, false, 1, 10, 10));
    assert(remote_animation_update_needed(true, false, 0, 10, 10, true));
    assert(remote_animation_update_needed(true, false, 0, 10, 11));
    assert(remote_animation_update_needed(true, false, 0, 10, nan_value));
    assert(!remote_animation_update_needed(false, true, 1, 10, 9));
    assert(!remote_animation_update_needed(true, true, 1, nan_value, 9));

    State state{};
    int calls = 0;
    const AnimationUpdateEngine engine{&calls, [](void* ctx, void*, float, float yaw,
                                                 float pitch, std::int32_t force) {
        ++*static_cast<int*>(ctx);
        assert(yaw == -179 && pitch == 10 && force == 1);
    }};
    std::uint8_t reset = 1;
    AnimationUpdateTiming clock{17, 10, 1.0f / 64, &reset};
    for (float previous : {9.0f, 10.0f, 11.0f, nan_value}) {
        std::memcpy(state.data() + 0x6C, &previous, sizeof previous);
        update_animation_state(state.data(), {10, -179, 0}, clock, engine);
        float actual;
        std::memcpy(&actual, state.data() + 0x6C, sizeof actual);
        assert(actual == (previous < 10 ? previous : 10 - clock.interval));
    }
    assert(calls == 4 && !reset);
    reset = 1;
    const auto saved = state;
    update_animation_state(state.data(), {nan_value, 0, 0}, clock, engine);
    clock.interval = 0;
    update_animation_state(state.data(), {}, clock, engine);
    assert(reset && state == saved && calls == 4);
}

void ownership() {
    State live, snapshot;
    live.fill(std::byte{0x55});
    copy_animation_state_for_prediction(snapshot.data(), live.data());
    for (std::size_t i = 0; i < snapshot.size(); ++i)
        assert(snapshot[i] == (i >= 0x13C && i < 0x150 ? std::byte{} : std::byte{0x55}));
    release_animation_state_vector(snapshot.data(), nullptr);
    live.fill(std::byte{0x77});
    restore_animation_state_from_backup(live.data(), snapshot.data());
    for (std::size_t i = 0; i < live.size(); ++i) {
        const bool owned = (i >= 0x5C && i < 0x6C) || (i >= 0x13C && i < 0x150);
        assert(live[i] == (owned ? std::byte{0x77} : std::byte{0x55}));
    }
    constexpr std::uintptr_t base = 4096;
    assert(cached_layer_index(base, base, 1) == 0);
    assert(cached_layer_index(base, base + 12 * 0x38, 13) == 12);
    assert(!cached_layer_index(base, base + 13 * 0x38, 14));
    assert(!cached_layer_index(base, base + 0x38, 1));
    assert(!cached_layer_index(base, base - 1, 13));
    assert(!cached_layer_index(base, base + 1, 13));
    assert(!cached_layer_index(0, base, 13));
}

void skeleton() {
    std::array<std::int32_t, 4> parents{-1, 0, 1, 0};
    std::array<std::uint32_t, 4> flags{1, 1, 1, 2};
    const BoneModelDescription model{true, 0, true, false, false, flags, parents, {}};
    std::array<RageVector, 4> positions{{{1, 0, 0}, {0, 2, 0}, {0, 0, 3}, {nan_value, 0, 0}}};
    std::array<BoneQuaternion, 4> rotations;
    rotations.fill({0, 0, 0, 1});
    std::array<Matrix3x4, 4> out{};
    out[3].rows[0][3] = 123;
    const Matrix3x4 root{{{0, -1, 0, 20}, {1, 0, 0, 30}, {0, 0, 1, 40}}};
    const auto compose = [&](int start) {
        return compose_skeleton_bone_transforms(model, root, positions, rotations, start, 1, out);
    };
    assert(compose(-1) && compose(2));
    assert(out[2].rows[0][3] == 18 && out[2].rows[1][3] == 31 && out[2].rows[2][3] == 43);
    assert(out[3].rows[0][3] == 123);
    const auto original = out;
    positions[0][0] = 50;
    parents[1] = 2;
    assert(!compose(-1) && !compose(2));
    parents[1] = -2;
    assert(!compose(2));
    parents[1] = 0;
    flags[1] = 0;
    assert(!compose(2));
    flags[1] = 1;
    assert(!compose(4) && !compose(-2));
    assert(!compose_skeleton_bone_transforms(model, root, positions, rotations, -1, 1,
                                             std::span{out}.first(2)));
    rotations[2][3] = 0;
    assert(!compose(-1));
    rotations[2][3] = nan_value;
    assert(!compose(-1));
    assert(std::memcmp(out.data(), original.data(), sizeof out) == 0);

    const auto cache = model_bone_cache(out.data(), 4, 3);
    assert(cache.size() == 3 && model_bone_cache(out.data(), 2, 3).empty());
    assert(model_bone_cache(out.data(), 257, 3).empty());
    assert(model_bone_cache(nullptr, 4, 3).empty());
    assert(model_bone_cache(out.data(), 4, -1).empty());
    RageVector origin{20, 30, 40};
    const RageVector next{21, 28, 44};
    assert(translate_cached_bones(cache, origin, next) == BoneTranslation::moved);
    assert(translate_cached_bones(cache, origin, next) == BoneTranslation::unchanged);
    assert(translate_cached_bones(cache, origin, {nan_value, 0, 0}) == BoneTranslation::invalid);
    assert(origin == next && out[3].rows[0][3] == 123);
    assert(out[2].rows[0][3] == 19 && out[2].rows[1][3] == 29 && out[2].rows[2][3] == 47);

    // Non-unit half-turn must rotate the child's offset without scaling it.
    positions[0][0] = 1;
    rotations[0] = {0, 0, 2, 0};
    rotations[2] = {0, 0, 0, 1};
    assert(compose(2));
    assert(out[2].rows[0][3] == 22 && out[2].rows[1][3] == 31 && out[2].rows[2][3] == 43);
}

void failed_build_restores_state() {
    std::uint32_t owner = 42;
    std::uintptr_t ik = 99;
    BoneBuildEntityState state{};
    state.owner_setup_flags = &owner;
    state.ik_owner_slot = &ik;
    state.layer_count = 13;
    state.last_layer_weight = 0.75f;
    std::array<std::uint32_t, 1> flags{0x100};
    std::array<std::int32_t, 1> parents{0};
    const BoneModelDescription model{true, 0, true, false, false, flags, parents, {}};
    const BoneBuildEngineCallbacks callbacks{
        nullptr,
        [](void*, auto& entity, const auto&, auto positions, auto rotations, float, std::uint32_t) {
            assert(entity.last_layer_weight == 0);
            positions[0] = {};
            rotations[0] = {0, 0, 0, 1};
        },
        [](void*, auto&, auto, std::uint32_t) { assert(false); }};
    const BoneMatrixBuildRequest request{{}, {}, 0, 0x100, -1, 1, true};
    std::array<Matrix3x4, 1> output{};
    assert(!build_bone_matrices(state, model, request, output, callbacks, {std::sin, std::cos}));
    assert(state.last_layer_weight == 0.75f && owner == 42 && ik == 99);
    assert(!state.setup_flags && !state.entity_flags && !state.effects);
}
}

int main() {
    timing();
    ownership();
    skeleton();
    failed_build_restores_state();
    std::puts("animfix visual checks: PASS");
}
