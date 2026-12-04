#include "skeet/rage/scanning_geometry.hpp"

namespace skeet::rage {
ScanIntersection intersect_scan_hitboxes(const RageRay& ray,
                                         std::span<const RageScanHitbox> hitboxes,
                                         const RageBoxClipper& clipper) {
    ScanIntersection result;
    for (std::size_t index = 0; index < hitboxes.size(); ++index) {
        const auto& hitbox = hitboxes[index];
        if (!(hitbox.capsule.radius > 0.f) && !clipper.clip) return {};
        RageTrace trace{};
        const int hit = hitbox.capsule.radius > 0.0f
            ? clip_rage_ray_to_capsule(ray, hitbox.capsule, trace)
            : clipper.clip(clipper.context, ray, hitbox, trace);
        if (hit < 0) continue;
        const float fraction = trace.start_solid ? 0.f : trace.fraction;
        if (!(fraction >= 0 && fraction < 1.f)) continue;
        if (fraction < result.fraction) {
            result = {static_cast<std::uint32_t>(index), fraction, true};
        } else if (fraction == result.fraction && hitbox.hitgroup != hitboxes[result.hitbox].hitgroup) {
            result.found = false;
        }
    }
    return result;
}
}
