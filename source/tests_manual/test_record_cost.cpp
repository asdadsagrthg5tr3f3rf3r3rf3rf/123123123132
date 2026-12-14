#include "skeet/rage/reliable_records.hpp"
#include <cassert>
#include <chrono>
#include <cstdio>
#include <random>
using namespace skeet;
using namespace skeet::rage;
using Ticks = std::vector<std::int32_t>;
static Ticks exhaustive(const client::PlayerState& player, int first, int last) {
    lagcomp::HistoryCursor cursor(player.history_continuity);
    std::array<int,32> ticks{};
    unsigned count = 0;
    for (unsigned age = 0; age < player.history.count; ++age) {
        const auto* r = player.history.find(age);
        if (!r || r->header.simulation_tick < first || !cursor.advance(r->header)) break;
        if (r->header.simulation_tick <= last && published_pose(player, age, *r))
            ticks[count++] = r->header.simulation_tick;
    }
    if (count < 4) return {ticks.begin(), ticks.begin() + count};
    const auto distance = [&](int t) { return std::abs(2LL*t - ticks[0] - ticks[count-1]); };
    int middle = ticks[1];
    for (unsigned i = 2; i < count-1; ++i)
        if (distance(ticks[i]) < distance(middle)) middle = ticks[i];
    return {ticks[0],middle,ticks[count-1]};
}
int main() {
    client::NativePlayerStateLayout native{};
    client::PlayerState player(native);
    lagcomp::LagRecordPool pool;
    auto& history = player.history;
    auto& live = player.history_continuity;
    player.correction_required = true;
    for (int tick = 100; tick < 140; ++tick) {
        live.observe(1,2,tick+1,tick,1.f/64,{});
        auto& r = lagcomp::push_history_record(history,pool);
        r = {};
        r.header.flags = 0x84;
        r.header.simulation_tick = tick;
        r.header.receive_tick = tick+1;
        r.animation.layer_count = 13;
        const auto init = [](auto& set) {
            for (auto& m : set) for (int i=0;i<3;++i) m.rows[i][i] = 1.f;
        };
        init(r.matrices);
        for (auto& alt : r.alternatives) init(alt.matrices);
        player.recorded_poses[history.first] = {live.generation,tick,tick+1,true,true};
    }
    const auto bench = [&](auto fn) {
        const auto start = std::chrono::steady_clock::now();
        int sum = 0;
        for (int i = 0; i < 10000; ++i) {
            auto result = fn(player,108 + (i & 1),139);
            sum += result.at(1);
        }
        assert(sum == 1240000);
        return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count()/10000;
    };
    const double old_us = bench(exhaustive), new_us = bench(reliable_ticks);
    std::printf("31/32 records, mean us per selection: exhaustive %.3f, lazy %.3f\n",old_us,new_us);
    std::mt19937 rng(19);
    for (int n=0; n<5000; ++n) {
        int tick = live.simulation_tick;
        for (unsigned age=0; age<history.count; ++age) {
            auto& r = history.at(age);
            r.header.simulation_tick = tick;
            r.header.origin[0] = rng()%80 == 0 ? 70.f : 0.f;
            r.alternatives[2].matrices[18].rows[2][2] = rng()%5 ? 1.f : 0.f;
            auto& stamp = player.recorded_poses[(history.first+age)&31];
            stamp.simulation_tick = tick;
            stamp.corrected = rng()%4 != 0;
            stamp.published = rng()%5 != 0;
            tick -= 1 + int(rng()%5);
        }
        const int first = 30 + int(rng()%120), last = first + int(rng()%90);
        assert(exhaustive(player,first,last) == reliable_ticks(player,first,last));
    }
    player.reset_history(pool);
    pool.finalize_free_records();
    std::puts("5000 mixed windows, damaged matrices and stale poses: PASS");
}
