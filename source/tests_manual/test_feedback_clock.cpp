#include "skeet/rage/resolver_feedback_guard.hpp"
#include <cassert>
int main() {
    using namespace skeet;
    lagcomp::BacktrackRangeAudit shot{};
    shot.command_number = 75;
    shot.captured = shot.selection_succeeded = true;
    auto& t = shot.selection;
    t.window_valid = t.adaptive = true;
    t.window_first = 90;
    t.window_last = 102;
    t.arrival_tick = 104;
    t.interval = 1.f / 64;
    t.correction_seconds = 4 * t.interval;
    rage::ResolverFeedbackGuard guard;
    const auto key = guard.key(75, 12);
    auto flags = rage::shot_time_flags(shot, 75, 100, 100);
    assert(flags && *flags == 0);
    guard.capture(key, {2, 22, 1, 100, 0, 0}, flags);
    t.arrival_tick += 32;
    assert(guard.time_flags(key) == 0);
    flags = rage::shot_time_flags(shot, 75, 100, 100);
    assert(flags == 4);
    assert(guard.replace(key, {2, 22, 1, 100, 0, 0}, flags));
    assert(guard.time_flags(key) == 4);
    assert(*rage::shot_time_flags(shot, 75, 89, 88) == (2 | 4 | 16));
    assert(!rage::shot_time_flags(shot, 76, 100, 100));
    guard.erase(key);
    assert(!guard.time_flags(key));
}
