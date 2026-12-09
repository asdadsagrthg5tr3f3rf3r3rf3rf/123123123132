#include "skeet/client/player_state.hpp"
#include "skeet/lagcomp/history_continuity.hpp"
#include "skeet/lagcomp/interpolation.hpp"
#include "skeet/lagcomp/record_validity.hpp"
#include "skeet/lagcomp/packet_capture.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <iostream>
using namespace skeet::lagcomp;

void test_defensive_yaw_recovery() {
    HistoryContinuity history;
    YawSequence yaw;
    int received = 100;
    unsigned handle = 7;
    Vector origin{};
    auto frame = [&](int first, int last, float angle, HistoryObservation expected, int count) {
        SimulationTickSpan span{first, last, std::max(0, last - first)};
        const auto result = history.observe_frame(1, handle, ++received, span, 1.f / 64, origin);
        assert(result == expected && span.count == count && span.first == last - count);
        if (result == HistoryObservation::new_segment || result == HistoryObservation::rejected)
            yaw.clear();
        if (result != HistoryObservation::visual_rollback && result != HistoryObservation::rejected)
            yaw.observe(last, angle);
    };
    using enum HistoryObservation;
    frame(9, 10, -17, new_segment, 1);
    frame(10, 11, 43, advanced, 1);
    frame(11, 12, -17, advanced, 1);
    frame(12, 13, 43, advanced, 1);
    assert(yaw.attempt(13, 0, 58) == 1);
    const auto generation = history.generation;
    const auto last_receive = history.receive_tick;
    frame(13, 10, -170, visual_rollback, 0);
    frame(10, 12, 90, visual_rollback, 0);
    frame(12, 13, -110, visual_rollback, 0);
    assert(history.simulation_tick == 13 && history.receive_tick == last_receive);
    assert(history.generation == generation && yaw.attempt(13, 0, 58) == 1);
    frame(13, 14, -17, advanced, 1);
    assert(yaw.attempt(14, 0, 58) == 0);
    frame(14, 11, 159, visual_rollback, 0);
    frame(11, 15, 43, advanced, 1);
    assert(yaw.attempt(15, 0, 58) == 1);
    frame(15, 12, 120, visual_rollback, 0);
    frame(12, 18, -17, advanced, 3);
    assert(!yaw.alternating(18));
    frame(18, 19, 43, advanced, 1);
    frame(19, 20, -17, advanced, 1);
    frame(20, 21, 43, advanced, 1);
    assert(yaw.alternating(21));
    frame(21, 18, 80, visual_rollback, 0);
    origin[0] = 100;
    frame(18, 22, -17, new_segment, 4);
    assert(history.generation > generation && !yaw.alternating(22));
    frame(22, 18, 120, visual_rollback, 0);
    ++handle;
    frame(18, 19, 90, new_segment, 1);
    assert(!history.replaying && !yaw.alternating(19));
}

int main() {
    test_defensive_yaw_recovery();
    LagRecordRing ring;
    LagRecordPool pool;
    pop_history_record(ring, pool);
    assert(pool.available() == 0 && ring.find(0) == nullptr);
    bool caught = false;
    try { (void)ring.at(0); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);
    for (int i = 0; i < 1000; ++i) {
        push_history_record(ring, pool).header.simulation_tick = i;
        assert(ring.at(0).header.simulation_tick == i);
        assert(ring.count == std::uint32_t(std::min(i + 1, 32)));
        for (unsigned age = 0; age < ring.count; ++age)
            assert(ring.at(age).header.simulation_tick == i - int(age));
        assert(!ring.find(ring.count) && !ring.find(UINT32_MAX));
    }
    clear_history_records(ring, pool);
    assert(pool.available() == 32);
    for (auto* slot : ring.records) assert(!slot);
    pop_history_record(ring, pool);
    clear_history_records(ring, pool);
    assert(pool.available() == 32);
    for (int i = 0; i < 32; ++i) push_history_record(ring, pool);
    assert(pool.available() == 0);
    clear_history_records(ring, pool);

    HistoryContinuity state;
    auto sample = [&](std::uintptr_t address, unsigned handle, int received, int simulated,
                      Vector origin = {}) {
        return state.observe(address, handle, received, simulated, 1.f / 64, origin);
    };
    assert(sample(0x1000, 0x101, 100, 90) == HistoryObservation::new_segment);
    auto generation = state.generation;
    assert(sample(0x1000, 0x101, 101, 90) == HistoryObservation::duplicate);
    assert(sample(0x1000, 0x101, 102, 89) == HistoryObservation::visual_rollback);
    assert(state.simulation_tick == 90 && state.generation == generation);
    assert(sample(0x1000, 0x101, 103, 91) == HistoryObservation::advanced);
    // Entity address reused, but the engine handle serial changed.
    assert(sample(0x1000, 0x201, 104, 92) == HistoryObservation::new_segment);
    assert(state.generation > generation);
    generation = state.generation;
    assert(sample(0x1000, 0x201, 2, 1) == HistoryObservation::new_segment);
    assert(state.generation > generation);
    assert(sample(0x1000, 0x201, 3, 2, {65, 0, 0}) == HistoryObservation::new_segment);
    assert(sample(0x1000, 0x201, 80, 70, {65, 0, 0}) == HistoryObservation::new_segment);
    state.invalidate();
    assert(!state.active);
    assert(sample(0x1000, 0x201, 81, 71, {65, 0, 0}) == HistoryObservation::new_segment);
    generation = state.generation;
    assert(sample(0x1000, 0x201, 82, 72,
                  {std::numeric_limits<float>::quiet_NaN(), 0, 0}) == HistoryObservation::rejected);
    assert(state.generation == generation);

    skeet::client::NativePlayerStateLayout native{};
    skeet::client::PlayerState owner(native);
    push_history_record(owner.history, pool).header.simulation_tick = 5;
    owner.publish_history();
    owner.fallback.header.flags = 4;
    owner.native.field_238 = 6;
    owner.history_continuity = state;
    owner.reset_history(pool);
    assert(!owner.history.count && !owner.native.history_count && !owner.native.field_238);
    assert(!owner.fallback.header.flags && owner.fallback.header.receive_tick == -1);
    assert(!owner.history_continuity.active && owner.history_continuity.generation > generation);
    const auto free_count = pool.available();
    owner.reset_history(pool);
    assert(pool.available() == free_count);

    HistoryRecordingState recording{};
    auto first = prepare_history_capture(recording, pool, true, false, 100, false);
    assert(first.kind == HistoryCaptureKind::inserted);
    first.record->header.simulation_tick = 100;
    assert(prepare_history_capture(recording, pool, true, false, 99, true).kind == HistoryCaptureKind::none);
    assert(prepare_history_capture(recording, pool, true, false, 100, false).kind == HistoryCaptureKind::none);
    assert(recording.ring.count == 1);
    clear_history_records(recording.ring, pool);

    float now = 10, interval = 1.f / 64, lerp = 2.f / 64;
    float *now_ptr = &now, *interval_ptr = &interval;
    int unlag = 200;
    std::uint32_t tick = 640, extra = 0;
    HistoryTickLiveGlobals globals{now_ptr, lerp, interval_ptr, unlag};
    HistoryTickTiming live{0, .03f, 0, 0, 0, 0, 0, &globals, &tick, &extra};
    const auto snapshot = resolve_history_tick_timing(live);
    const auto window = calculate_history_tick_window(snapshot);
    LagRecord record{};
    record.header.flags = 4;
    record.header.simulation_tick = 638;
    assert(record_time_valid(record, snapshot));
    now = 50; interval = 1.f / 128; lerp = .3f; unlag = 100; tick = 6400;
    const auto stable = calculate_history_tick_window(snapshot);
    assert(stable.first == window.first && stable.last == window.last);
    assert(record_time_valid(record, snapshot) && !record_time_valid(record, live));
    assert(!snapshot.live_globals && !snapshot.live_tick_d4 && !snapshot.live_tick_18c);

    // The recording path must use the supplied clock, not sample the engine again.
    // A null engine makes an accidental resample fail immediately.
    EntityNetvars offsets{};
    const int frame_number = 1, command = 1, received = 123;
    const int* previous_command = nullptr;
    const int* current_command = nullptr;
    EntityStateRuntime runtime{
        offsets, nullptr, nullptr, interval, interval, frame_number, command,
        previous_command, current_command, nullptr, nullptr, nullptr, nullptr};
    std::array<std::byte, 32> player{};
    capture_history_packet(owner, true, player.data(), runtime, 16, &received);
    auto packets = make_player_history_timeline(owner);
    assert(packets.packet_count == 1);
    assert(packets.packets[packets.packet_head].field_18 == received);
    owner.reset_history(pool);

    auto& older = push_history_record(ring, pool);
    older.header.simulation_tick = 99;
    auto& newer = push_history_record(ring, pool);
    newer.header.simulation_tick = 101;
    HistoryTickWindow interpolation{90, 100, 90};
    assert(history_interpolation_source(ring, 0, newer, 101, 0, interpolation) == &older);
    older.header.simulation_tick = 102;
    assert(!history_interpolation_source(ring, 0, newer, 101, 0, interpolation));
    older.header.simulation_tick = 99;
    older.header.origin[0] = 65;
    assert(!history_interpolation_source(ring, 0, newer, 101, 0, interpolation));
    older.header.origin[0] = std::numeric_limits<float>::quiet_NaN();
    assert(!history_interpolation_source(ring, 0, newer, 101, 0, interpolation));
    clear_history_records(ring, pool);
    pool.finalize_free_records();
    assert(pool.available() == 0);
    std::cout << "history lifecycle / continuity / time snapshot: PASS\n";
}
