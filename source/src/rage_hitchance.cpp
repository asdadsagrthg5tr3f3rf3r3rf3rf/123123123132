#include "skeet/rage_hitchance.hpp"
#include "rage_math.hpp"
#include "skeet/rage/scanning_geometry.hpp"
#include <cmath>

namespace skeet {
namespace {
RageRay sample_ray(const RageHitchanceInput& input, const RageSpreadSample& sample) noexcept {
    RageVector direction;
    for (unsigned i = 0; i < 3; ++i)
        direction[i] = (sample.first * input.basis.first[i] + input.basis.center[i]) +
                       sample.second * input.basis.second[i];
    const float length = std::sqrt((direction[0] * direction[0] + direction[1] * direction[1]) +
                                   direction[2] * direction[2]);
    const float inverse = 1.0f / (length + 0x1p-23f);
    for (auto& component : direction)
        component *= inverse;
    const float normalized_length = std::sqrt(
        (direction[0] * direction[0] + direction[1] * direction[1]) + direction[2] * direction[2]);
    const float scale = input.distance / (normalized_length + 0x1p-23f);
    for (auto& component : direction)
        component *= scale;
    return {input.origin, direction};
}
}

RageHitchance evaluate_rage_hitchance(const RageHitchanceInput& input,
                                      const std::array<RageSpreadSample, 32>& samples,
                                      const RageBoxClipper& box_clipper) {
    std::uint32_t hits = 0;
    for (const auto& sample : samples) {
        const auto ray = sample_ray(input, sample);
        const auto contact = rage::intersect_scan_hitboxes(ray, input.hitboxes, box_clipper);
        if (!contact.found) continue;
        const auto group = input.hitboxes[contact.hitbox].hitgroup;
        if (input.preferred_hitgroup == 1 && group != 1) continue;
        if (input.record_count <= 1 && input.preferred_hitgroup != group &&
            !(rage_detail::hitgroup_multipliers[std::uint32_t(group) & 15U] >=
              input.minimum_hitgroup_multiplier))
            continue;
        ++hits;
    }
    return {hits, float(hits) * 0.03125f};
}
} // namespace skeet
