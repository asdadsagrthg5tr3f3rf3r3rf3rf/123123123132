#include "skeet/lagcomp/resolver_activity.hpp"
#include "skeet/rage/shot_log.hpp"
#include "skeet/menu/preview_animation.hpp"
#include "skeet/esp/warning_timer.hpp"
#include <cassert>
#include <cstdio>
#include <array>
using namespace skeet;
int main() {
    using Activity = lagcomp::ResolverActivity;
    Activity state;
    for (int i = 0; i < 100; ++i)
        state.update(true, true, true, true, true, 15, 1.f / 64, 170, 89);
    assert(state.mode == Activity::Mode::bot && state.bypass());
    auto step = [&](int n = 1, float yaw = 0, float pitch = 0) {
        state.update(false, true, true, false, false, n, 1.f / 64, yaw, pitch);
    };
    for (int i = 0; i < 128; ++i)
        step(1, 0, 89);
    step(1, 130, 0);
    assert(state.bypass());
    step(2);
    assert(state.bypass());
    step();
    step(2);
    assert(state.active());
    for (int i = 0; i < 1000; ++i)
        state.update(false, true, false, false, false, 0, 1.f / 64, 0, 0);
    assert(state.active());
    for (int i = 0; i < 68; ++i)
        step();
    assert(state.bypass());
    step(8);
    assert(state.active());
    state = {};
    state.update(false, true, false, true, false, 0, 1.f / 64, 0, 0);
    assert(state.active());
    state.update(false, false, true, true, true, 16, 1.f / 64, 165, 89);
    assert(state.bypass());
    state.update(false, true, true, false, true, 1, 1.f / 64, 0, 0);
    assert(state.active());
    state = {};
    for (int i = 0; i < 16; ++i)
        step(1, 55, 0);
    assert(state.active());
    state = {};
    step();
    assert(state.bypass());
    rage::ShotLogSnapshot shot{};
    shot.valid = true;
    shot.desync = rage::shot_desync(std::bit_cast<std::uint32_t>(-179.f), 175.f);
    assert(shot.desync == 6.f);
    assert(rage::shot_log_metadata(&shot).find("desync: 6.0\xc2\xb0") != std::string::npos);
    assert(rage::shot_desync(std::bit_cast<std::uint32_t>(175.f), -179.f) == -6.f);
    for (std::size_t offset : {0x40u, 0x48u}) {
        std::array<std::byte, 0x75c> model{};
        assert(!ui::PreviewAnimation::from_constructor(model).handle);
        auto set = [&](auto v, std::size_t at) {
            std::memcpy(model.data() + offset + at, &v, sizeof v);
        };
        set(std::uint16_t(0xffff), 0);
        set(0xffffffffu, 4);
        set(30.f, 24);
        auto found = ui::PreviewAnimation::from_constructor(model);
        assert(found.handle == offset && found.sequence() == offset + 16 &&
               found.time() == offset + 28);
        set(2.f, 24);
        assert(!ui::PreviewAnimation::from_constructor(model).handle);
    }
    using namespace esp::warning_timer;
    assert(remaining(2, 7, 2) == 1 && remaining(2, 7, 7) == 0 && remaining(2, 2, 2) == 0);
    float previous = 1.f;
    for (int i = 0; i <= 100; ++i) {
        auto left = remaining(2, 7, 2 + i * .05f);
        const auto a = direction(left, 0), b = direction(left, 1);
        assert(std::abs(a.x + b.x) < 1.e-5 && std::abs(a.y - b.y) < 1.e-5);
        assert(a.y <= previous + .0001f && direction(left, .5f).y == -1.f);
        previous = a.y;
    }
    assert(previous == -1.f && icon_ink(0, false) == icon_ink(400, true));
    for (int d = 1; d <= 400; ++d)
        assert(icon_ink(d, true) >= icon_ink(d - 1, true));
    float result = smooth_distance(250, 20, .02f);
    assert(result < 250 && result > 20);
    assert(std::abs(smooth_distance(result, 20, .02f) - smooth_distance(250, 20, .04f)) < .001f);
    puts("Bot / stable / lag / rollback / angle / desync / animation layout / timer checks passed");
}
