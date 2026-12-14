#include "skeet/lagcomp/command_history_window.hpp"
#include "skeet/lagcomp/history_continuity.hpp"
#include "skeet/rage/shot_log.hpp"
#include "skeet/rage/targeting.hpp"
#include <cassert>
#include <cstring>
#include <limits>

using namespace skeet;
int main() {
    client::CommandFrame frame{};
    int cap = 102;
    std::memcpy(reinterpret_cast<std::byte*>(&frame) + 0x144, &cap, sizeof cap);
    lagcomp::HistoryTickTiming timing{1.5625f, 1.f/64, .02f, 1.f/64, 200,
                                      102, 0, nullptr, nullptr, nullptr, 100, 0};
    auto window = lagcomp::command_history_window(frame, timing);
    int output = -1;
    assert(window.ticks.first == 88 && window.ticks.last == 101);
    assert(window.final_command_tick(88, 88, timing.latency_198, timing.interval, cap, output));
    assert(output == 89);
    assert(window.final_command_tick(101, 101, timing.latency_198, timing.interval, cap, output));
    assert(output == 102);
    assert(!window.final_command_tick(87, 87, timing.latency_198, timing.interval, cap, output));
    assert(!window.final_command_tick(102, 102, timing.latency_198, timing.interval, cap, output));
    assert(!window.final_command_tick(100, 99, timing.latency_198, timing.interval, cap, output));
    assert(!window.final_command_tick(101, 101, 2.f/64, timing.interval, cap, output));
    assert(output == 102);
    const auto nan = std::numeric_limits<float>::quiet_NaN();
    const auto inf = std::numeric_limits<float>::infinity();
    for (float invalid : {nan, inf, -1.f})
        assert(!window.final_command_tick(100, 100, invalid, timing.interval, cap, output));
    for (float invalid : {nan, inf, -1.f, 0.f})
        assert(!window.final_command_tick(100, 100, 0, invalid, cap, output));
    assert(!window.final_command_tick(100, 100, 1e30f, timing.interval, cap, output));
    timing.command_tick = 101;
    auto delayed = lagcomp::command_history_window(frame, timing);
    assert(!delayed.final_command_tick(88, 88, timing.latency_198, timing.interval, cap, output));
    timing.ping_spike_rewind_ticks = 3;
    delayed = lagcomp::command_history_window(frame, timing);
    // The rewind limit and the 200 ms correction window must both admit the tick.
    // Tick 86 is 250 ms old at arrival. With 35.625 ms correction it misses the window.
    assert(delayed.ticks.first == 87);
    assert(delayed.final_command_tick(87, 87, timing.latency_198, timing.interval, cap, output));
    assert(!delayed.final_command_tick(86, 86, timing.latency_198, timing.interval, cap, output));
    timing.interpolation = .04f;
    delayed = lagcomp::command_history_window(frame, timing);
    assert(delayed.ticks.first == 86);
    assert(delayed.final_command_tick(86, 86, timing.latency_198, timing.interval, cap, output));
    assert(!delayed.final_command_tick(85, 85, timing.latency_198, timing.interval, cap, output));
    window.valid = false;
    assert(!window.final_command_tick(100, 100, 0, timing.interval, cap, output));
    window.valid = true;
    window.ticks = {INT32_MAX-1, INT32_MAX, INT32_MAX-1};
    assert(!window.final_command_tick(INT32_MAX, INT32_MAX, timing.interval, timing.interval,
                                      INT64_MAX, output));

    lagcomp::HistoryContinuity live;
    live.observe(1000, 123, 102, 100, 1.f/64, {0, 0, 0});
    auto selected = live;
    assert(selected.matches(live));
    live.observe(1000, 123, 103, 101, 1.f/64, {1, 0, 0});
    assert(selected.matches(live));
    live.observe(1000, 123, 104, 102, 1.f/64, {100, 0, 0});
    assert(!selected.matches(live));
    live = selected;
    live.invalidate();
    assert(!selected.matches(live));
    live = selected;
    live.observe(1000, 124, 103, 101, 1.f/64, {0, 0, 0});
    assert(!selected.matches(live));
    live = selected;
    live.observe(1001, 123, 103, 101, 1.f/64, {0, 0, 0});
    assert(!selected.matches(live));
    live = selected;
    live.observe(1000, 123, 103, 101, 1.f/128, {0, 0, 0});
    assert(!selected.matches(live));
    live = selected;
    live.observe(1000, 123, 101, 101, 1.f/64, {0, 0, 0});
    assert(!selected.matches(live));
    live = selected;
    live.observe(1000, 123, 200, 200, 1.f/64, {0, 0, 0});
    assert(!selected.matches(live));
    live = selected;
    lagcomp::LagRecord newest{}, older{};
    newest.header.flags = older.header.flags = 4;
    newest.header.simulation_tick = 100;
    newest.header.receive_tick = 102;
    older.header.simulation_tick = 99;
    older.header.receive_tick = 101;
    lagcomp::LagRecordRing ring;
    ring.count = 2;
    ring.records[0] = &newest;
    ring.records[1] = &older;
    const auto valid_source = [&] { return lagcomp::history_source_is_current(ring, live, 99, 101); };
    rage::TargetRecordHistory selection{live.origin, 0, 2, {}};
    selection.records[0] = &newest.header;
    selection.records[1] = &older.header;
    assert(rage::choose_target_record(selection, 99, live.interval).record == &older.header);
    assert(valid_source());
    assert(!lagcomp::history_source_is_current(ring, live, 99, 100));
    older.header.origin[0] = 65;
    assert(!valid_source());
    older.header.origin[0] = nan;
    assert(!valid_source());
    older.header.origin[0] = 0;
    newest.header.flags = 0;
    assert(!rage::choose_target_record(selection, 99, live.interval).record);
    assert(!valid_source());
    newest.header.flags = 4;
    newest.header.simulation_tick = 98;
    assert(!valid_source());
    newest.header.simulation_tick = 100;
    ring.records[1] = nullptr;
    assert(!valid_source());
    ring.count = 33;
    assert(!valid_source());
    ring.count = 0;
    assert(!valid_source());
    rage::ShotLogBook logs;
    rage::ShotLogSnapshot shot;
    shot.valid = true;
    shot.command = 500;
    shot.id = 1;
    logs.add(shot);
    shot.command = 501;
    shot.id = 2;
    logs.add(shot);
    assert(logs.find(500, 1));
    logs.cancel(500);
    assert(!logs.find(500, 1));
    assert(logs.find(501, 2));

}
