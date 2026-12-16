#include "skeet/rage/reliable_records.hpp"
#include <cassert>
#include <chrono>
#include <cstdio>
#include <random>
#include <algorithm>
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
    return {ticks.begin(), ticks.begin() + count};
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
    const auto bench = [&](const char* label, auto measure) {
        using Clock = std::chrono::steady_clock;
        std::array<double, 2000> times{};
        unsigned sum = 0;
        for (unsigned i = 0; i < times.size(); ++i) {
            const auto start = Clock::now();
            sum += measure(108 + (i & 1));
            times[i] = std::chrono::duration<double,std::micro>(Clock::now()-start).count();
        }
        assert(sum > 0);
        std::sort(times.begin(), times.end());
        std::printf("%s (us) p50 %.3f p95 %.3f p99 %.3f checksum %u\n",
            label, times[999], times[1899], times[1979], sum);
    };
    bench("all published matrices", [&](int first){ return exhaustive(player, first, 139).size(); });
    bench("plan + first usable pose", [&](int first){
        auto plan = plan_records(player,first,139);
        auto count = std::popcount(plan.remaining);
        const auto age = plan.take();
        return published_pose(player, age, history.at(age)) ? count : 0;
    });
    bench("plan + all usable poses", [&](int first){
        auto plan = plan_records(player,first,139);
        unsigned count = 0;
        while (plan.remaining) {
            const auto age = plan.take();
            count += published_pose(player, age, history.at(age));
        }
        return count;
    });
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
        const auto reference = exhaustive(player,first,last);
        assert(reference == reliable_ticks(player,first,last));
        auto plan = plan_records(player,first,last);
        Ticks reached;
        while (plan.remaining) {
            const auto age = plan.take();
            const auto& r = history.at(age);
            if (published_pose(player, age, r)) reached.push_back(r.header.simulation_tick);
        }
        std::sort(reached.begin(), reached.end(), std::greater<int>());
        assert(reference == reached);
    }
    player.reset_history(pool);
    pool.finalize_free_records();
    std::puts("5000 mixed windows, damaged matrices and stale poses: PASS");
}
