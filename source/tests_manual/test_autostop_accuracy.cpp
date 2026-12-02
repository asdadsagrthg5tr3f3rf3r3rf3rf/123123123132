#include "skeet/rage/spread.hpp"
#include <cassert>

int main() {
    using namespace skeet::rage;
    std::array<SpreadSeed, 256> seeds;
    seeds.fill({1, 0, 0, 1, 1, 1});
    auto* plane = seeds.data();
    SpreadTables tables(plane, plane);
    SpreadCache cache{};
    SpreadParameters weapon{7, 0, .03125f, .25f, 0, 1, false};
    const auto refresh = [&](bool force) {
        return prepare_spread_cache(cache, weapon, .09375f, 51, true, tables, {}, {}, {}, force);
    };
    assert(refresh(false));
    assert(cache.primary[0].first == .25f && cache.compensated[0].first == .0625f);
    weapon.inaccuracy = .125f;
    weapon.spread = .015625f;
    assert(refresh(true));
    for (const auto& sample : cache.primary)
        assert(sample.first == .125f && sample.second == .015625f);
    assert(&final_spread_samples(cache, true, &cache.primary) == &cache.primary);
    assert(&final_spread_samples(cache, false, &cache.compensated) == &cache.compensated);
    assert(&final_spread_samples(cache, true, nullptr) == &cache.compensated);
    assert(&final_spread_samples(cache, false, nullptr) == &cache.primary);
    assert(cache.generation == 51);
}
