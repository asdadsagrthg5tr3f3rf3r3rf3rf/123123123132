#pragma once
#include "skeet/rage/scanning.hpp"
#include "skeet/rage/scanning_geometry.hpp"
#include "skeet/rage/scanning_chance.hpp"
#include "skeet/rage_safety.hpp"

namespace skeet::rage::scan_detail {
struct Model {
    const void* header = nullptr;
    std::vector<RageLocalHitbox> hitboxes;
    std::vector<std::uint32_t> bones;
};
Model model(void* player, const ScanModelOffsets&);
bool teammate_blocks(const ScanContext&, const RageVector& point);
struct Geometry {
    std::vector<RageScanHitbox> primary;
    std::array<std::vector<RageScanHitbox>, 3> alternatives;
    std::array<std::vector<RageScanHitbox>, 6> extra_alternatives;
    bool has_extra_alternatives = false;
    RageResolverHitboxes views() const noexcept {
        return {alternatives[0], alternatives[1], alternatives[2]};
    }
    bool is_point_safe(const RageRay& ray, std::int32_t requested_hitgroup,
                       float minimum_multiplier, const RageBoxClipper& clipper) const {
        if (!rage_point_safe(ray, requested_hitgroup, minimum_multiplier, views(), clipper))
            return false;
        if (!has_extra_alternatives)
            return true;
        const RageResolverHitboxes minus_yaw{extra_alternatives[0], extra_alternatives[1],
                                             extra_alternatives[2]};
        const RageResolverHitboxes plus_yaw{extra_alternatives[3], extra_alternatives[4],
                                            extra_alternatives[5]};
        return rage_point_safe(ray, requested_hitgroup, minimum_multiplier, minus_yaw, clipper) &&
               rage_point_safe(ray, requested_hitgroup, minimum_multiplier, plus_yaw, clipper);
    }
};
struct ProjectedPoint {
    RageVector position{};
    RageVector direction{};
    std::int32_t hitbox = -1, hitgroup = -1;
    bool found = false;
};
ProjectedPoint project(const ScanContext&, const Geometry&, const RageVector&, float range);
bool wall_path_allows_shot(const ScanContext&, const TargetCandidate&,
                           const lagcomp::LagRecord&, std::int32_t minimum_damage,
                           bool verify_pose = false);
float minimum_multiplier(const ScanPolicy&, std::int32_t health, std::int32_t damage,
                         std::int32_t hitgroup, std::int32_t weapon_id) noexcept;
RageSpreadBasis spread_basis(const RageVector&) noexcept;
RageHitchance normal_chance(const ScanContext&, void* player, const Geometry&,
                            const RageSpreadBasis&, float range, std::int32_t hitgroup,
                            float minimum_multiplier);
void refine(const ScanContext&, const ScanPolicy&, std::int32_t health, void* player,
            BallisticEntity target, const Geometry&, TargetPoint&);
}
