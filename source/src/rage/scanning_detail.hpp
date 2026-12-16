#pragma once
#include "skeet/rage/scanning.hpp"
#include "skeet/rage/scan_buffers.hpp"
#include "skeet/rage/scanning_geometry.hpp"
#include "skeet/rage/scanning_chance.hpp"
#include "skeet/rage_safety.hpp"

namespace skeet::rage::scan_detail {
bool same_scan_model(void* player, const ScanModelOffsets&, const ScanResult&);
void scan_deferred_points(ScanContext&, ScanResult&, TargetCandidate&,
                          const lagcomp::LagRecord&, std::uint32_t& ballistic_evaluations);
bool load_model(void* player, const ScanModelOffsets&, Model&);
Model model(void* player, const ScanModelOffsets&);
bool teammate_blocks(const ScanContext&, const RageVector& point);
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
