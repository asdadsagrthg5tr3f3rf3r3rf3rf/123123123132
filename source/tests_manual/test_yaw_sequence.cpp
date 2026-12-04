#include "skeet/lagcomp/yaw_sequence.hpp"
#include <cassert>
#include <limits>

int main() {
    using skeet::lagcomp::YawSequence;
    YawSequence samples;
    auto sequence = [&](float a, float b) {
        samples.clear();
        for (int tick = 0; tick < 4; ++tick) {
            samples.observe(tick, tick % 2 ? b : a);
            assert(samples.alternating(tick) == (tick == 3));
        }
    };
    sequence(-17, 43);
    assert(samples.attempt(3, 0, 58) == 1);
    samples.observe(4, -17);
    assert(samples.attempt(4, 0, 58) == 0);
    sequence(-30, 30);
    assert(samples.attempt(3, 0, 58) == 1);
    assert(!samples.attempt(3, 0, 60));
    samples.observe(4, -30);
    assert(samples.attempt(4, 0, 58) == 2);
    samples.observe(4, -30);
    assert(samples.alternating(4));
    samples.observe(4, 30);
    assert(!samples.alternating(4));
    sequence(152, -148);
    assert(samples.attempt(3, 169, 58) == 1);
    samples.observe(5, 152);
    assert(!samples.alternating(5));
    sequence(-30, 30);
    samples.clear();
    assert(!samples.alternating(3));
    for (int tick = 4; tick <= 12; ++tick) {
        samples.observe(tick, tick * 40.f);
        assert(!samples.alternating(tick));
    }
    sequence(-30, 30);
    samples.observe(4, std::numeric_limits<float>::quiet_NaN());
    assert(!samples.alternating(4));
}
