#pragma once
#include "skeet/rage_hitchance.hpp"

namespace skeet::rage {
struct ScanIntersection {
    std::uint32_t hitbox = 0;
    float fraction = 1.0f;
    bool found = false;
};
ScanIntersection intersect_scan_hitboxes(const RageRay&, std::span<const RageScanHitbox>,
                                         const RageBoxClipper&);
}
