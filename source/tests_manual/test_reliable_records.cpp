#include "skeet/rage/reliable_records.hpp"
#include "skeet/rage/hit_priority.hpp"
#include "skeet/rage/shot_log.hpp"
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
    assert(reliable_ticks(player, 100, 106) == Ticks({106, 103, 100}));
    assert(reliable_ticks(player, 101, 105) == Ticks({105, 103, 101}));
    assert(reliable_ticks(player, 105, 109) == Ticks({106, 105}));
    assert(reliable_ticks(player, 106, 106) == Ticks({106}));
    assert(reliable_ticks(player, 107, 111).empty());
    assert(reliable_ticks(player, 110, 108).empty());
    auto& middle = ring.at(3);
    auto& stamp = player.recorded_poses[(ring.first + 3) & 31U];
    stamp.corrected = false;
    assert(reliable_ticks(player, 100, 106) == Ticks({106,104,100}));
    player.correction_required = false;
    assert(reliable_ticks(player, 100, 106) == Ticks({106,103,100}));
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
    assert(shot_log_metadata(&log).find("record: middle, anim: corrected") != std::string::npos);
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
    middle.header.origin[0] = 65.f;
    assert(reliable_ticks(player, 100, 106) == Ticks({106,105,104}));
    middle.header.origin[0] = 0.f;
    for (auto tick : {109, 110, 111, 112, 113, 114, 120}) add(tick);
    assert(reliable_ticks(player, 104, 120) == Ticks({120,112,104}));
    for (int tick = 121; tick <= 156; ++tick) add(tick);
    assert(reliable_ticks(player, 100, 156) == Ticks({156,141,125}));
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
void ranking() {
    TargetCandidate candidate{};
    const std::array points{point(186,.5f,1),point(1,.95f,2),point(0,1.f,3),
        point(35,1.f,4,0),point(99,.8f,5),point(22,.6f,2)};
    select_hit_points(candidate, points, .5f);
    assert(candidate.primary.damage == 1 && candidate.alternate_first.damage == 99);
    assert(candidate.alternate_second.damage == 186);
    assert(!viable_hit(point(1,std::numeric_limits<float>::quiet_NaN(),1),0));
    assert(!viable_hit(point(1,.49f,1),.5f));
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
    int checked = 0;
    auto* choice = best_record_hit(batch, [&](auto& trial, const auto& original, int& tick) {
        ++checked;
        tick = 106 - int(&original-source.data()) * 3;
        trial.primary.chance = tick == 103 ? .95f : .89f;
        return tick != 106;
    });
    assert(checked == 3 && choice == &source[1] && choice == batch.candidates[0]);
    assert(best_record_hit(batch, [](auto&, const auto&, int&) {return false;}) == nullptr);
    choice = best_record_hit(batch, [&](auto& trial, const auto& original, int& tick) {
        tick = 106 - int(&original-source.data()) * 3;
        trial.primary.chance = .85f;
        return true;
    });
    assert(choice == &source[0]);
    source[0] = candidate;
    batch.count = 1;
    choice = best_record_hit(batch, [](auto& trial, const auto&, int&) {
        return trial.primary.hitbox == 5;
    });
    assert(choice && choice->primary.hitbox == 5 && !(choice->flags & 0x18U));
}
}
int main() {
    records();
    ranking();
    std::puts("history, corrected animation, continuity, record selection and fallback: PASS");
}
