#pragma once
#include "skeet/lagcomp/records.hpp"
#include <bit>
#include <cmath>

namespace skeet::resolver_runtime {
inline int pose_variant(const lagcomp::LagRecordHeader& header, std::uint8_t attempt) noexcept {
    const auto cycle = attempt % 3;
    if (header.resolver_index < 3) return (cycle + 1) % 3;
    float delta = std::bit_cast<float>(header.player_history_1ac) -
                  std::bit_cast<float>(header.player_history_180);
    if (std::fabs(delta) > 180.f)
        delta -= std::round(delta / 360.f) * 360.f;
    if (cycle == 2) return 1;
    return (cycle == 0) == (delta > 0.f) ? 0 : 2;
}

inline int variant_index(const lagcomp::LagRecordHeader& header, std::uint8_t attempt) noexcept {
    if (!(header.flags & 0x80u) || !header.resolver_index || header.resolver_index > 3) return -1;
    return pose_variant(header, attempt);
}

inline unsigned feedback_slot(const lagcomp::LagRecordHeader& header, std::uint8_t attempt) noexcept {
    if (header.resolver_index == 3) return pose_variant(header, attempt);
    return attempt % 3;
}
}
