#include "skeet/rage_safety.hpp"
#include "rage_math.hpp"
#include "skeet/rage/scanning_geometry.hpp"

namespace skeet {
bool rage_point_safe(const RageRay& ray, std::int32_t requested_hitgroup, float minimum_multiplier,
                     const RageResolverHitboxes& hypotheses, const RageBoxClipper& clipper,
                     std::span<const RageScanHitbox> primary) {
    const auto intersects = [&](std::span<const RageScanHitbox> hitboxes) {
        const auto contact = rage::intersect_scan_hitboxes(ray, hitboxes, clipper);
        if (!contact.found) return false;
        const auto group = hitboxes[contact.hitbox].hitgroup;
        if (requested_hitgroup == 1) {
            if (group != 1) return false;
        } else if (!(rage_detail::hitgroup_multipliers[std::uint32_t(group) & 15U] >= minimum_multiplier)) {
            return false;
        }
        return true;
    };
    if (!primary.empty() && !intersects(primary)) return false;
    for (const auto& hitboxes : hypotheses)
        if (!intersects(hitboxes)) return false;
    return true;
}
} // namespace skeet
