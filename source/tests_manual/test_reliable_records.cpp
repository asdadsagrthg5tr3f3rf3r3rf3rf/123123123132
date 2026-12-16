#include "skeet/rage/reliable_records.hpp"
#include "skeet/rage/hit_priority.hpp"
#include "skeet/rage/shot_log.hpp"
#include "skeet/rage/acquisition.hpp"
#include "skeet/rage_damage.hpp"
#include <cassert>
#include <cstdio>
#include <limits>

using namespace skeet;
using namespace skeet::rage;

namespace {
void matrix_set(HitboxMatrices& matrices) {
    for (auto& m : matrices)
        for (int i = 0; i != 3; ++i) m.rows[i][i] = 1.f;
}
void records() {
    client::NativePlayerStateLayout native{};
    client::PlayerState player(native);
    lagcomp::LagRecordPool pool;
    auto& ring = player.history;
    auto& live = player.history_continuity;
    player.correction_required = true;
    const auto add = [&](int tick) {
        live.observe(1, 2, tick + 1, tick, 1.f / 64, {});
        auto& r = lagcomp::push_history_record(ring, pool);
        r.header.flags = 0x84;
        r.header.simulation_tick = tick;
        r.header.receive_tick = tick + 1;
        r.animation.layer_count = 13;
        r.animation.pose_parameters[11] = .4f;
        matrix_set(r.matrices);
        for (auto& a : r.alternatives) matrix_set(a.matrices);
        player.recorded_poses[ring.first] = {live.generation, tick, tick + 1, true, true};
    };
    using Ticks = std::vector<std::int32_t>;
    for (int tick = 100; tick <= 106; ++tick) add(tick);
    assert(reliable_ticks(player, 100, 106) == Ticks({106,105,104,103,102,101,100}));
    assert(reliable_ticks(player, 101, 105) == Ticks({105,104,103,102,101}));
    assert(reliable_ticks(player, 105, 109) == Ticks({106, 105}));
    assert(reliable_ticks(player, 106, 106) == Ticks({106}));
    assert(reliable_ticks(player, 107, 111).empty());
    assert(reliable_ticks(player, 110, 108).empty());
    const auto* anchor = ring.find(0);
    auto forecast = *anchor;
    forecast.header.simulation_tick = 108;
    assert(matches_projected_pose(player, anchor, forecast, 108, 106, 107, 2));
    assert(!matches_projected_pose(player, anchor, forecast, 108, 106, 107, 1));
    assert(!matches_projected_pose(player, anchor, forecast, 108, 106, 108, 2));
    assert(!matches_projected_pose(player, ring.find(1), forecast, 108, 105, 106, 3));
    forecast.header.flags &= ~0x80U;
    assert(!matches_projected_pose(player, anchor, forecast, 108, 106, 107, 2));
    forecast.header.flags |= 0x80U;
    forecast.matrices[4] = {};
    assert(!matches_projected_pose(player, anchor, forecast, 108, 106, 107, 2));
    auto& middle = ring.at(3);
    auto& stamp = player.recorded_poses[(ring.first + 3) & 31U];
    stamp.corrected = false;
    assert(reliable_ticks(player, 100, 106) == Ticks({106,105,104,102,101,100}));
    player.correction_required = false;
    assert(reliable_ticks(player, 100, 106) == Ticks({106,105,104,103,102,101,100}));
    player.correction_required = true;
    stamp.corrected = true;
    auto copy = middle;
    ShotLogSnapshot log{};
    log.valid = true;
    auto& audit = log.backtrack_audit;
    audit.hit_first = true;
    audit.candidate_count = 3;
    audit.candidate_newest_tick = 106;
    audit.candidate_oldest_tick = 100;
    audit.source_tick = 103;
    assert(matches_recorded_pose(player, &middle, copy, 103, &audit.corrected_pose));
    auto flagged = middle;
    flagged.header.flags |= 0x40U;
    flagged.header.resolver_index = 1;
    const auto original = flagged;
    auto resolved = flagged;
    resolver_runtime::advance_flagged_resolver_attempt(resolved, 4U);
    assert(prepared_from_source(flagged, resolved, 103, true));
    assert(!prepared_from_source(flagged, resolved, 103, false));
    assert(!std::memcmp(&flagged, &original, sizeof flagged));
    ++resolved.header.resolver_mode;
    assert(!prepared_from_source(flagged, resolved, 103, true));
    assert(shot_log_metadata(&log).find("record: interior, anim: corrected") != std::string::npos);
    audit.minimum_damage = 100;
    assert(shot_log_metadata(&log).find("min: 100") != std::string::npos);
    audit.damage_override = true;
    audit.minimum_damage = 70;
    assert(shot_log_metadata(&log).find("min: 70 (override)") != std::string::npos);
    audit.predicted_ticks = 2;
    audit.scanned = 4;
    assert(shot_log_metadata(&log).find("record: extrapolated") != std::string::npos);
    assert(shot_log_metadata(&log).find("predicted: +2") != std::string::npos);
    audit.predicted_ticks = 0;
    audit.candidate_count = 1;
    audit.corrected_pose = false;
    assert(shot_log_metadata(&log).find("record: only, anim: captured") != std::string::npos);
    copy.animation.layers[1].words[4] = 1;
    assert(!matches_recorded_pose(player, &middle, copy, 103));
    copy = middle;
    copy.animation.pose_parameters[11] = .5f;
    assert(!matches_recorded_pose(player, &middle, copy, 103));
    copy = middle;
    copy.header.resolver_mode++;
    assert(!matches_recorded_pose(player, &middle, copy, 103));
    assert(!matches_recorded_pose(player, nullptr, middle, 103));
    copy = middle;
    copy.alternatives[1].matrices[18] = {};
    assert(!usable_pose(copy));
    copy = middle;
    copy.matrices[0].rows[2][3] = std::numeric_limits<float>::quiet_NaN();
    assert(!usable_pose(copy));
    copy = middle;
    copy.animation.layer_count = 14;
    assert(!usable_pose(copy));
    stamp.generation++;
    assert(!matches_recorded_pose(player, &middle, middle, 103));
    stamp.generation--;
    live.replaying = true;
    assert(reliable_ticks(player, 100, 106).empty());
    live.replaying = false;
    const float step = live.interval;
    live.interval = 0.f;
    assert(reliable_ticks(player, 100, 106).empty());
    live.interval = step;
    middle.header.origin[0] = 65.f;
    assert(reliable_ticks(player, 100, 102).empty());
    assert(reliable_ticks(player, 100, 106) == Ticks({106,105,104}));
    middle.header.origin[0] = 0.f;
    for (auto tick : {109, 110, 111, 112, 113, 114, 120}) add(tick);
    assert(reliable_ticks(player, 104, 120) == Ticks({120,114,113,112,111,110,109,106,105,104}));
    for (int tick = 121; tick <= 156; ++tick) add(tick);
    const auto full = reliable_ticks(player, 100, 156);
    assert(full.size() == 32 && full.front() == 156 && full.back() == 125);
    for (int i = 0; i < 32; ++i) assert(full[i] == 156 - i);
    assert(!matches_recorded_pose(player, &middle, copy, 103));
    player.reset_history(pool);
    assert(reliable_ticks(player, 100, 156).empty());
    for (const auto& entry : player.recorded_poses) assert(!entry.published);
    pool.finalize_free_records();
}

TargetPoint point(int damage, float chance, int id, unsigned flags = 1) {
    TargetPoint p{};
    p.position[0] = float(id);
    p.flags = flags;
    p.damage = damage;
    p.hitbox = id;
    p.chance = chance;
    return p;
}
void damage_override() {
    AcquisitionTargetSettings settings{};
    const auto resolve = [&](bool active, int raw, int health) {
        settings.option(0xE0, active);
        settings.words[5] = rage_minimum_damage(raw, health, 0, 1.f, 95);
        settings.hit_first = true;
        const int result = settings.scan_policy().minimum_damage;
        settings.hit_first = false;
        assert(result == settings.scan_policy().minimum_damage);
        return result;
    };
    for (int hp : {1,20,50,100}) for (int raw = 0; raw <= 126; ++raw)
        assert(resolve(false, raw, hp) == resolve(true, raw, hp));
    assert(resolve(false, 10, 70) == 10);
    assert(resolve(true, 70, 20) == 25);
    assert(resolve(true, 100, 20) == 20);
    assert(resolve(true, 105, 20) == 25);
    assert(resolve(false, 0, 50) == rage_minimum_damage(0, 50, 0, 1.f, 95));
    assert(resolve(false, 1, 20) == 1);
    // Admission belongs to the native scan, even for an override.
    for (int damage : {1, 33, 99, 100, 105}) {
        RagePointAdmissionState state{};
        const RagePointRequirements limits{100, damage, .5f, false};
        RagePointScore score{damage - 1, 1, 1, .6f, 0};
        assert(!admit_rage_point(score, limits, state, {}, 0));
        score = {damage, 1, 1, .6f, 0};
        assert(admit_rage_point(score, limits, state, {}, 0));
    }
}
void waves() {
    struct Search { RecordPlan plan; bool predict; unsigned seen, simulated; };
    std::array<Search,64> searches{};
    for (auto& search : searches) {
        search.plan.remaining = ~0U;
        search.plan.transitions = 1U << 7;
        search.predict = true;
    }
    const auto scan = [&](Search& search, bool predicted) {
        if (predicted) {
            assert(search.seen == ~0U && !search.simulated);
            ++search.simulated;
            search.predict = false;
            return true;
        }
        auto age = search.plan.take();
        if (search.plan.visited <= 3)
            assert(age == (search.plan.visited == 3 ? 7 : search.plan.visited - 1));
        assert(!(search.seen & (1U << age)));
        search.seen |= 1U << age;
        return age == 0 || age == 4;
    };
    std::span<Search> all(searches);
    assert(next_record_wave(all, scan));
    for (auto& s : searches) assert(s.seen == 1 && s.simulated == 0);
    // Reject the first batch. All players get another chance, including the last index.
    assert(next_record_wave(all, scan));
    for (auto& s : searches) assert(s.seen == 159 && s.simulated == 0);
    assert(next_record_wave(all, scan));
    assert(!next_record_wave(all, scan));
    for (auto& s : searches) assert(s.seen == ~0U && s.simulated == 1);
    SearchDelay elapsed;
    elapsed.observe(11, 1, &all, 1, 80, 5, 17, 1.);
    elapsed.observe(11, 1, &all, 1, 80, 5, 17, 1., {}, true);
    elapsed.observe(12, 1, &all, 1, 80, 5, 17, 1.01);
    assert(elapsed.no_point == 1 && elapsed.timer.began == 1.);
    elapsed.observe(13, 1, &all, 1, 80, 6, 17, 1.02);
    assert(elapsed.no_point == 0 && elapsed.timer.began == 1.02);
    elapsed.observe(13, 1, &all, 1, 80, 6, 17, 1.02, {0,1,0}, true);
    elapsed.observe(14, 1, &all, 1, 80, 6, 17, 1.02);
    assert(elapsed.rejected == 1 && elapsed.past.path == 1);
    elapsed.observe(15, 1, &all, 1, 80, 6, 18, 1.03);
    assert(!elapsed.rejected && !elapsed.past.any());
}
void search_time() {
    struct Case { int empty, rejected; double elapsed_ms; };
    for (Case c : {Case{0,3,47.2}, Case{2,4,93.3}, Case{3,5,127.}}) {
        SearchDelay history;
        int target = 0;
        const int count = c.empty + c.rejected;
        for (int i = 0; i < count; ++i) {
            const auto time = 3. + i * (c.elapsed_ms - .4) / (count * 1000.);
            // A replay of this command replaces its provisional outcome.
            history.observe(100+i, 4, &target, 1, 100, 51, 1, time, {9,9,9}, true);
            history.observe(100+i, 4, &target, 1, 100, 51, 1, time,
                            i < c.empty ? PointFailures{} : PointFailures{0,1,2}, true);
        }
        const double end = 3. + c.elapsed_ms / 1000.;
        history.observe(100+count, 4, &target, 1, 100, 51, 1, end-.0004, {1,0,0});
        ShotLogSnapshot log{};
        log.valid = log.backtrack_audit.hit_first = true;
        log.backtrack_audit.scanned = 1;
        log.command = 100+count;
        history.capture(log, &target, end);
        assert(log.search_known && std::abs(log.search_ms - .4)<1.e-8);
        assert(std::abs(log.search_span_ms - c.elapsed_ms)<1.e-8);
        assert(log.no_point_commands == c.empty && log.rejected_commands == c.rejected);
        assert(log.point_failures.record == 1 && log.point_failures.path == unsigned(c.rejected));
        assert(log.point_failures.final_check == unsigned(c.rejected)*2);
        const auto text = shot_log_metadata(&log);
        assert(text.find("search cmd: 0.4ms") != std::string::npos);
        assert(text.find("search span: "+shot_log_real(c.elapsed_ms,"ms")) != std::string::npos);
        assert(text.find("failed points: record=1") != std::string::npos);
        std::puts(text.c_str());
        history.observe(log.command+2, 4, &target, 1, 100, 51, 1, end+.05);
        assert(!history.no_point && !history.rejected && !history.past.any());
        log.search_known = false;
        history.capture(log, &target, end+.06);
        assert(!log.search_known);
    }
}
void reserve() {
    TargetCandidate candidate{};
    std::array all{point(130,1,0),point(130,1,1),point(130,1,2),point(118,.9f,3),
                   point(118,.8f,3),point(95,.75f,4),point(95,.25f,5)};
    select_hit_points(candidate,all,.5f);
    TargetBatch batch;
    batch.count = 1;
    batch.candidates[0] = &candidate;
    std::array<unsigned,6> trials{};
    auto evaluate = [&](auto& trial, const auto& original) {
        assert(original.primary.hitbox == 0);
        ++trials[trial.primary.hitbox];
        return trial.primary.hitbox == 4;
    };
    assert(!best_record_hit(batch, [](const auto&) { return 10; }, evaluate));
    assert(try_reserve_points(candidate,all,.5f,evaluate));
    assert((trials == std::array<unsigned,6>{1,1,1,1,1,0}));
    assert(candidate.primary.hitbox==4 && !(candidate.flags & 0x18U));
    const auto kept = candidate.primary.position;
    assert(!try_reserve_points(candidate,all,.5f,[](auto&,const auto&){ return false; }));
    assert(candidate.primary.position==kept);

    scan_detail::ScanResult result;
    result.target = &batch;
    lagcomp::LagRecord original{}, copy{};
    original.header.simulation_tick = 123;
    original.header.receive_tick = 128;
    result.geometry.primary.resize(19);
    result.bind(original);
    assert(result.matches(original, &batch));
    assert(!result.matches(original, &candidate));
    copy = original;
    assert(!result.matches(copy, &batch));
    result.bind(copy);
    ++copy.header.receive_tick;
    assert(!result.matches(copy, &batch));
    result.reset();
    assert(!result.matches(original, &batch));
}
void ranking() {
    TargetCandidate candidate{};
    const std::array points{point(186,.5f,1),point(70,.95f,2),point(0,1.f,3),
        point(35,1.f,4,0),point(99,.8f,5),point(100,.6f,6)};
    select_hit_points(candidate, points, .5f);
    assert(candidate.primary.damage == 70 && candidate.alternate_first.damage == 99);
    assert(candidate.alternate_second.damage == 100);
    assert(!viable_hit(point(100,std::numeric_limits<float>::quiet_NaN(),1),0));
    assert(!viable_hit(point(100,.49f,1),.5f));
    assert(viable_hit(point(1,1.f,1),0));
    std::array<TargetCandidate,80> source{};
    std::array<std::uint32_t,2> mask{};
    for (int i = 0; i < 80; ++i) {
        source[i].entity_index = 16;
        source[i].primary = point(185-i, .9f, i % 3);
    }
    assert(collect_target_candidates(source, {7,0,0}, 0, mask).count == 1);
    assert(collect_target_candidates(source, {~0U,~0U,~0U}, 0, mask, true).count == 80);
    auto batch = collect_target_candidates(source, {7,0,0}, 0, mask, true);
    assert(batch.count == 3);
    const auto limits = [&](const auto& original) {
        return 106 - int(&original-source.data()) * 3;
    };
    int checked = 0;
    auto* choice = best_record_hit(batch, limits, [&](auto&, const auto& original) {
        ++checked;
        return &original != &source[0];
    });
    assert(checked == 2 && choice == &source[1] && choice == batch.candidates[0]);
    assert(best_record_hit(batch, limits, [](auto&, const auto&) {return false;}) == nullptr);
    checked = 0;
    choice = best_record_hit(batch, limits, [&](auto&, const auto&) { ++checked; return true; });
    assert(choice == &source[0] && checked == 1);
    source[0] = candidate;
    batch.count = 1;
    checked = 0;
    choice = best_record_hit(batch, limits, [&](auto& trial, const auto&) {
        ++checked;
        trial.primary.damage = 0;
        return true;
    });
    assert(!choice && checked == 3 && source[0].primary.damage == 70);
    choice = best_record_hit(batch, [](const auto&) { return 105; },
        [](auto& trial, const auto&) {return trial.primary.hitbox == 5;});
    assert(choice && choice->primary.hitbox == 5 && !(choice->flags & 0x18U));
    for (int i = 0; i < 3; ++i) {
        source[i] = candidate;
        source[i].primary = point(120,.8f,i);
        source[i].alternate_first = point(110,.7f,4);
        source[i].alternate_second = point(100,.6f,5);
    }
    source[2].primary.chance = .95f;
    batch.count = 3;
    checked = 0;
    choice = best_record_hit(batch, limits, [&](auto&, const auto&) { ++checked; return true; });
    assert(choice == &source[2] && checked == 1);
    std::printf("Three records, nine eligible points, full evaluations on success: %d\n",checked);
}
}
int main() {
    records();
    damage_override();
    waves();
    search_time();
    reserve();
    ranking();
    std::puts("history, corrected animation, minimum damage, override and fallback: PASS");
}
