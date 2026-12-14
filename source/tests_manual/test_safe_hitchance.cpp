#include "skeet/rage/scanning_chance.hpp"
#include "skeet/rage/targeting_commit.hpp"
#include <cassert>
#include "skeet/rage/scanning_geometry.hpp"

int main() {
    using namespace skeet;
    using namespace skeet::rage;
    std::array<RageSpreadSample, 32> samples{};
    std::array<RageScanHitbox, 3> boxes{};
    ScanSafeHitchanceInput input{};
    input.range = 100;
    input.basis.center = {1, 0, 0};
    input.hitgroup = 2;
    input.minimum_hitgroup_multiplier = 1;
    const auto plan = plan_final_hitchance(true, .5f, 8, 1, {});
    assert(plan.samples == 32 && plan.failure_budget == 18);
    for (unsigned mask = 0; mask < 8; ++mask) {
        for (unsigned i = 0; i < boxes.size(); ++i) {
            float y = mask & (1u << i) ? 0.f : 10.f;
            boxes[i] = {2, {{50, y, -1}, {50, y, 1}, 1}, nullptr, {}};
            input.hypotheses[i] = {&boxes[i], 1};
        }
        const std::uint8_t penetration = 0;
        FinalHitchanceSample final{nullptr, 0, penetration, 0, 0, {}, {}, {}, input.basis,
            1, input.hitgroup, 1, 1, true, input.hypotheses, {}, {}, {}};
        int traces = 0;
        const RageRay ray{{}, {100, 0, 0}};
        const bool hit = final_safe_sample_hits(ray, final, [&] { ++traces; return true; });
        assert(hit == (mask == 7) && traces == int(hit));
        assert(!final_safe_sample_hits(ray, final, [] { return false; }));
        auto scan = evaluate_scan_safe_hitchance(input, samples, {});
        assert(scan.hits == (mask == 7 ? 32u : 0u));
        assert(scan.fraction == (mask == 7 ? 1.f : 0.f));
        if (mask == 7) {
            RageScanHitbox primary = boxes[0];
            final.primary = input.primary = {&primary, 1};
            assert(final_safe_sample_hits(ray, final, [] { return true; }));
            assert(evaluate_scan_safe_hitchance(input, samples, {}).hits == 32);
            primary.capsule.first[1] = primary.capsule.second[1] = 10.f;
            assert(!final_safe_sample_hits(ray, final, [] { return true; }));
            assert(evaluate_scan_safe_hitchance(input, samples, {}).hits == 0);
            input.primary = {};
        }
    }
    // Stop only once even perfect remaining samples cannot meet the slider.
    int clips = 0;
    RageBoxClipper clipper{&clips, [](void* data, const RageRay&, const RageScanHitbox&, RageTrace&) {
        ++*static_cast<int*>(data);
        return -1;
    }};
    RageScanHitbox miss{};
    input.primary = {&miss, 1};
    input.minimum_chance = .75f;
    assert(evaluate_scan_safe_hitchance(input, samples, clipper).hits == 0 && clips == 9);
    input.minimum_chance = 0.f;
    clips = 0;
    assert(evaluate_scan_safe_hitchance(input, samples, clipper).hits == 0 && clips == 32);
    input.primary = {};
    input.hitgroup = 1;
    input.hypotheses[0] = {};
    assert(evaluate_scan_safe_hitchance(input, samples, {}).hits == 0);
    std::array<RageScanHitbox, 2> overlapping{{
        {1, {{50,0,-1}, {50,0,1}, 2}, nullptr, {}},
        {8, {{48,0,-1}, {48,0,1}, 2}, nullptr, {}}
    }};
    const RageRay ray{{}, {100,0,0}};
    for (auto& pose : input.hypotheses) pose = overlapping;
    RageHitchanceInput normal{{}, input.basis, 100, overlapping, 3, 1, 1};
    assert(intersect_scan_hitboxes(ray, overlapping, {}).hitbox == 1);
    assert(evaluate_rage_hitchance(normal, samples, {}).hits == 0);
    assert(evaluate_scan_safe_hitchance(input, samples, {}).hits == 0);
    overlapping[1].capsule.first[0] = overlapping[1].capsule.second[0] = 52;
    assert(evaluate_rage_hitchance(normal, samples, {}).hits == 32);
    assert(evaluate_scan_safe_hitchance(input, samples, {}).hits == 32);
    overlapping[1].capsule = overlapping[0].capsule;
    assert(!intersect_scan_hitboxes(ray, overlapping, {}).found);
}
