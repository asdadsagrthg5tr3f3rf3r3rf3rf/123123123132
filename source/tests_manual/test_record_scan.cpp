#include "skeet/rage/record_candidates.hpp"
#include "skeet/rage/scan_buffers.hpp"
#include "skeet/rage/single_target.hpp"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>

using namespace skeet;
using namespace skeet::rage;

namespace {
unsigned calls = 0;
float sine(float angle) { ++calls; return std::sin(angle); }
float cosine(float angle) { ++calls; return std::cos(angle); }
void hitboxes() {
    std::mt19937 rng(331);
    std::array<RageLocalHitbox, 19> descriptors{};
    for (auto& h : descriptors) {
        h.minimum = {-1,-2,-3};
        h.maximum = {4,5,6};
        h.radius = 3;
        h.engine_hitbox = &h;
        for (auto& angle : h.rotation) angle = float(int(rng()%360)-180);
    }
    const RageTrigonometry trig{sine, cosine};
    std::vector<Matrix3x4> rotations;
    prepare_hitbox_rotations(descriptors, trig, rotations);
    assert(calls == 6 * 19);
    std::vector<RageScanHitbox> cached;
    std::vector<RageAimPoint> points, extra;
    HitboxMatrices matrices{};
    for (unsigned pose = 0; pose < 256; ++pose) {
        for (auto& matrix : matrices)
            for (int i=0; i<3; ++i) {
                matrix.rows[i][i] = 1.f;
                matrix.rows[i][3] = float(rng()%3000);
            }
        const unsigned before = calls;
        transform_scan_hitboxes(descriptors, matrices, rotations, cached);
        assert(calls == before);
        const auto reference = prepare_rage_scan_hitboxes(descriptors, matrices, trig);
        assert(reference.size() == 19 && cached.size() == reference.size());
        for (unsigned i=0; i<19; ++i) {
            assert(reference[i].engine_hitbox == cached[i].engine_hitbox);
            assert(reference[i].capsule.first == cached[i].capsule.first);
            assert(reference[i].capsule.second == cached[i].capsule.second);
            assert(!std::memcmp(&reference[i].transform, &cached[i].transform, sizeof(Matrix3x4)));
        }
        const RagePointGeneration settings{{},~0U,pose%2 ? ~0U : 0U,.7f,0.f,50,true};
        points.clear();
        for (unsigned i : {3,4,0,6,8,7,10,9,17,15,18,16,11,12})
            append_regular_hitbox_points(settings,i,descriptors,cached,points,extra);
        const auto expected = generate_rage_regular_points(settings, descriptors,
            std::span<const RageScanHitbox,19>(reference.data(),19));
        assert(points.size()==expected.size());
        for (unsigned n=0; n<points.size(); ++n) {
            assert(points[n].position==expected[n].position);
            assert(points[n].scale==expected[n].scale && points[n].flags==expected[n].flags);
        }
    }
    rotations.clear();
    transform_scan_hitboxes(descriptors, matrices, rotations, cached);
    assert(cached.empty());
}
float clock_sample(void*) { return 108.f/64; }
int health(void*) { return 20; }
void hs_limits() {
    client::CommandFrame frame{};
    frame.field_1d4 = 2;
    const int cap = 135;
    std::memcpy(reinterpret_cast<std::byte*>(&frame)+0x144, &cap, sizeof cap);
    RecordCandidateBindings timing{};
    timing.current_time = 2.f;
    timing.interval = 1.f/64;
    timing.maximum_unlag_ms = 200;
    lagcomp::CommandHistoryWindow window;
    window.valid = true;
    window.ticks = {116,140,64};
    constrain_record_window(window,frame,timing);
    assert(window.valid && window.ticks.first==116 && window.ticks.last==140);
    window.adaptive = false;
    constrain_record_window(window,frame,timing);
    assert(window.valid && window.ticks.first==117 && window.ticks.last==135);
    window.ticks = {128,132,128};
    constrain_record_window(window,frame,timing);
    assert(window.valid && window.ticks.first==128 && window.ticks.last==132);
    window.ticks = {136,138,128};
    constrain_record_window(window,frame,timing);
    assert(!window.valid);
}
void projection() {
    client::NativePlayerStateLayout native{};
    client::PlayerState player(native);
    lagcomp::LagRecordPool pool;
    auto& history = player.history;
    for (int tick=104; tick<=106; ++tick) {
        auto& live = player.history_continuity;
        live.observe(1,2,tick+1,tick,1.f/64,{});
        auto& record = lagcomp::push_history_record(history,pool);
        record = {};
        record.header.flags = 4;
        record.header.simulation_tick = tick;
        record.header.receive_tick = tick + 1;
        record.animation.layer_count = 1;
        for (auto& matrix : record.matrices)
            for (int i=0; i<3; ++i) matrix.rows[i][i] = 1;
        player.recorded_poses[history.first] = {live.generation,tick,tick+1,true,true};
    }
    int received = 107;
    std::memcpy(reinterpret_cast<std::byte*>(&native)+0x168,&received,sizeof received);
    void* engine[15]{};
    engine[14] = reinterpret_cast<void*>(&clock_sample);
    auto* table = engine;
    RecordCandidateBindings timing{};
    timing.engine_client = &table;
    timing.interval = timing.receive_interval = 1.f/64;
    timing.prediction_limit = 7;
    client::CommandFrame frame{};
    frame.field_d4 = 110;
    assert(projected_record_tick(frame,nullptr,player,timing,107,108)==108);
    assert(projected_record_tick(frame,nullptr,player,timing,105,106)==-1);
    assert(projected_record_tick(frame,nullptr,player,timing,107,107)==-1);
    unsigned packets = 7;
    std::memcpy(reinterpret_cast<std::byte*>(&native)+0x238,&packets,sizeof packets);
    assert(projected_record_tick(frame,nullptr,player,timing,107,108)==-1);
    packets = 0;
    std::memcpy(reinterpret_cast<std::byte*>(&native)+0x238,&packets,sizeof packets);
    timing.prediction_limit = 1;
    assert(projected_record_tick(frame,nullptr,player,timing,107,108)==-1);
    timing.prediction_limit = 7;
    history.at(1).header.flags |= 0x200;
    assert(projected_record_tick(frame,nullptr,player,timing,107,108)==-1);
    player.reset_history(pool);
    pool.finalize_free_records();

    void* target[123]{};
    target[122] = reinterpret_cast<void*>(&health);
    auto* slots = target;
    for (bool override_active : {false,true})
        for (int raw=1; raw<=126; ++raw) {
            AcquisitionTargetSettings settings{};
            settings.option(0xE0,override_active);
            settings.words[5] = raw;
            apply_target_minimum_damage(frame,&slots,settings,0);
            assert(int(settings.words[5]) == (raw>=100 ? 20+raw-100 : std::min(raw,25)));
        }
}
}
int main() {
    hitboxes();
    hs_limits();
    projection();
    std::puts("256 poses, regular points, native damage, HS and extrapolation bounds: PASS");
}
