#include "skeet/client/player_state.hpp"
#include "skeet/rage/resolver_feedback_guard.hpp"
#include "skeet/rage/shot_log.hpp"
#include <cassert>
#include <cstdio>
#include <string>
#include <string_view>

using namespace skeet;
using namespace std::literals;

int main() {
    using enum lagcomp::HistoryObservation;
    constexpr lagcomp::HistoryClocks previous{101, 2.5f};
    assert(!lagcomp::history_clock_rollback(previous, previous));
    assert(!lagcomp::history_clock_rollback(previous, {102, 3}));
    assert(lagcomp::history_clock_rollback(previous, {100, 3}) == "server_tick_rollback"sv);
    assert(lagcomp::history_clock_rollback(previous, {102, 2}) == "real_time_rollback"sv);
    assert(lagcomp::history_clock_rollback(previous, {100, 2}) == "both_clocks_rollback"sv);

    client::NativePlayerStateLayout native{};
    client::PlayerState player(native);
    lagcomp::LagRecordPool pool;
    auto& history = player.history_continuity;
    constexpr float step = 1.f / 64;
    assert(history.observe(1, 2, 100, 102, step, {}) == new_segment);
    const auto original = history;
    const char* segment = nullptr;
    auto sample = [&](int received, int simulated, float distance, float interval = 1.f / 64) {
        auto copy = original;
        lagcomp::SimulationTickSpan span{102, simulated, 1};
        return copy.observe_frame(1, 2, received, span, interval, {distance, 0, 0}, &segment);
    };
    assert(sample(99, 103, 0) == new_segment && segment == "receive_tick_rollback"sv);
    assert(sample(101, 101, 0) == visual_rollback && !segment);
    assert(sample(101, 102, 0) == duplicate && !segment);
    assert(sample(101, 103, 64) == advanced && !segment);
    assert(sample(101, 103, 65) == new_segment && segment == "origin_jump"sv);
    assert(sample(101, 166, 0) == advanced && !segment);
    assert(sample(101, 167, 0) == new_segment && segment == "simulation_gap"sv);
    assert(sample(101, 103, 0, step / 2) == new_segment && segment == "interval_changed"sv);

    rage::ResolverFeedbackGuard guard;
    const auto key = guard.key(145263, 75);
    assert(!guard.captured_generation(key));
    rage::ResolverShotIdentity shot{16, 2, original.generation, 102, 1, 1};
    guard.capture(key, shot);
    const lagcomp::HistoryResetContext clocks{previous, lagcomp::HistoryClocks{100, 3}, 101, {}};
    player.reset_history(pool, "server_tick_rollback", clocks);
    const auto invalidated = history.generation;
    player.reset_history(pool, "dormant", clocks);
    assert(history.generation == invalidated);
    assert(history.observe(1, 2, 101, 103, step, {}) == new_segment);
    auto live = shot;
    live.generation = history.generation;
    assert(!guard.consume(key, live));
    assert(guard.snapshot_mismatch(key, live) == "history_changed"sv);
    const auto captured = guard.captured_generation(key);
    assert(captured == original.generation);
    const auto* event = player.history_resets.find(*captured);
    assert(event && event->after == invalidated && event->reason == "server_tick_rollback"sv);
    const auto detail = rage::format_history_reset(*captured, live.generation, event);
    assert(detail.find("receive_tick_before=100 receive_tick_after=101") != std::string::npos);
    assert(detail.find("sim_tick_before=102 sim_tick_after=n/a") != std::string::npos);
    assert(detail.find("server_tick_before=101 server_tick_after=100") != std::string::npos);
    assert(detail.find("real_time_before=2.5 real_time_after=3") != std::string::npos);

    rage::ShotLogSnapshot log{};
    auto& d = log.miss_diag;
    d.stage = rage::MissDiagStage::classified_ray;
    d.guard_rejection = guard.snapshot_mismatch(key, live);
    d.ray_intersected_hitbox = d.confirmed_impact = d.record_ready = d.clear_path = true;
    d.raw_shot_flags = 0x100;
    assert(rage::shot_log_miss_cause(log, 0, 0x100, true) == "unknown");
    const auto text = rage::format_missed_shot(log, 0, 0x100, true);
    assert(text.starts_with("Missed shot (cause unknown)"));
    assert(text.ends_with("(resolver feedback skipped: target history reset)"));
    d.record_expired = true;
    assert(rage::shot_log_miss_cause(log, 0, 0x100, true) == "backtrack expired (past sv_maxunlag)");
    d.guard_rejection = nullptr;
    assert(rage::format_missed_shot(log, 0, 0x100, true).find("feedback skipped") == std::string::npos);
    for (int i = 0; i < 8; ++i) {
        player.reset_history(pool, "dormant", clocks);
        assert(history.observe(1, 2, 102+i, 104+i, step, {}) == new_segment);
    }
    assert(!player.history_resets.find(*captured));
    assert(rage::format_history_reset(*captured, history.generation, nullptr).ends_with("reset_reason=unavailable"));
    guard.erase(key);
    assert(!guard.captured_generation(key));
    std::puts("history reset trace and miss classification PASS");
}
