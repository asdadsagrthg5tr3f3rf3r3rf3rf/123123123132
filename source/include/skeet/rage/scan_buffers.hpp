#pragma once
#include "scanning.hpp"
#include "record_plan.hpp"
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
struct ScanResult {
    Geometry geometry;
    std::vector<TargetPoint> accepted;
    struct Deferred {
        RageAimPoint point;
        RagePointReference reference;
        bool restore_reference;
    };
    std::vector<Deferred> deferred;
    ScanPolicy policy{};
    RagePointAdmissionState admission{};
    std::uint32_t descriptor_flags = 0;
    const lagcomp::LagRecord* owner = nullptr;
    void* target = nullptr;
    const void* header = nullptr;
    const void* descriptors = nullptr;
    int tick = 0, received = 0;
    bool stale = false, reserve_used = false;
    PointFailures failures{};

    void reset() noexcept {
        owner = nullptr;
        accepted.clear();
        deferred.clear();
        stale = reserve_used = false;
    }
    void bind(const lagcomp::LagRecord& record) noexcept {
        owner = &record;
        tick = record.header.simulation_tick;
        received = record.header.receive_tick;
    }
    bool matches(const lagcomp::LagRecord& record, void* player) const noexcept {
        return !stale && player && target == player && owner == &record &&
               record.header.simulation_tick == tick && record.header.receive_tick == received &&
               geometry.primary.size() == record.matrices.size();
    }
};
// Only used by synchronous scans. Keep vector capacity between commands,
// but never reuse a model identity after starting another command.
struct Buffers {
    std::array<Model, 64> models;
    std::array<ScanResult, 64> results;
    std::vector<RageAimPoint> points, extra;
};
}
