#pragma once
#include "rage_hitchance.hpp"
#include "rage_segments.hpp"

namespace skeet {
using RageResolverHitboxes = std::array<std::span<const RageScanHitbox>, 3>;
bool rage_point_safe(const RageRay&, std::int32_t requested_hitgroup,
                     float minimum_hitgroup_multiplier, const RageResolverHitboxes&,
                     const RageBoxClipper&,
                     std::span<const RageScanHitbox> primary = {});
} // namespace skeet
