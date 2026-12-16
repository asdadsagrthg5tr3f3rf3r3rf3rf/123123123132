#pragma once
#include "scanning.hpp"
#include "skeet/rage_safety.hpp"

namespace skeet::rage::scan_detail {
struct Model {
    const void* header = nullptr;
    const void* descriptors = nullptr;
    std::vector<RageLocalHitbox> hitboxes;
    std::vector<std::uint32_t> bones;
    std::vector<Matrix3x4> rotations;
};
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
// Only used by synchronous scans. Keep vector capacity between commands,
// but never reuse a model identity after starting another command.
struct Buffers {
    std::array<Model, 64> models;
    Geometry geometry;
    std::vector<RageAimPoint> points, extra;
    std::vector<TargetPoint> accepted;
};
}
