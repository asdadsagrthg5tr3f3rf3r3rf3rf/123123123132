#include "skeet/rage/hit_priority.hpp"
#include "skeet/lagcomp/history_profile.hpp"
#include "scanning_detail.hpp"
#include "skeet/rage/acquisition.hpp"
#include "skeet/anti_aim/targets.hpp"
#include "skeet/engine/interface_call.hpp"
#include "skeet/rage_safe_points.hpp"
#include "skeet/rage/safepoint_polygon.hpp"
#include "../rage_safe_point_detail.hpp"
#include "../rage_math.hpp"
#include <cmath>
#include <immintrin.h>

namespace skeet::rage {
namespace {
void descriptors(const ScanContext& context, const ScanPolicy& policy,
                 const lagcomp::LagRecord& record, const scan_detail::Model& local,
                 const scan_detail::Geometry& geometry, const ScanHypothesisMatrices* additional,
                 std::vector<RageAimPoint>& result, std::vector<RageAimPoint>& extra) {
    constexpr unsigned order[]{3, 4, 0, 6, 8, 7, 10, 9, 17, 15, 18, 16, 11, 12};
    const RagePointGeneration settings{context.origin,
                                       policy.hitboxes.regular,
                                       policy.multipoint_mask,
                                       policy.point_scale,
                                       context.spread,
                                       context.accuracy_percent,
                                       (context.configuration_flags & 4U) != 0};
    result.clear();
    for (const auto index : order) {
        append_regular_hitbox_points(settings, index, local.hitboxes, geometry.primary, result, extra);
        const auto& hitbox = geometry.primary[index];
        const auto group = index == 11 || index == 12
                               ? 0x200U
                               : 1U << (std::uint32_t(local.hitboxes[index].hitgroup) & 31U);
        if (!(record.header.flags & 0x80U) || !(policy.hitboxes.safe & group) ||
            !(hitbox.capsule.radius > 0.0f))
            continue;
        const auto center = rage_point_detail::midpoint(hitbox.capsule);
        std::array<Matrix3x4, 9> matrices;
        std::size_t count = 0;
        if (additional) {
            for (const auto& yaw : *additional)
                for (const auto& hypothesis : yaw)
                    matrices[count++] = hypothesis[index];
        } else {
            for (const auto& hypothesis : record.alternatives)
                matrices[count++] = hypothesis.matrices[index];
        }
        std::vector<RageAimPoint> safe;
        if (index != 0) {
            safe = generate_rage_body_safe_points(settings, center, record.header.origin, index,
                                                  local.hitboxes[index], {matrices.data(), count});
        } else if (additional) {
            //433FE9C0 returns before head/body occlusion when the optional
            //nine-set pointer is present. Bounds still consume all nine sets.
            auto bounds = rage_point_detail::build_safe_point_bounds(
                context.origin, center, local.hitboxes[0], {matrices.data(), count});
            if (bounds.points.empty()) {
                const auto poly = compute_safe_polygon_points(
                    context.origin, center, local.hitboxes[0], {matrices.data(), count}, true, 1.0f);
                if (poly.valid)
                    for (std::size_t i = 0; i < poly.edge_count; ++i)
                        bounds.points.push_back(
                            {poly.edge_points[i], 1.0f, local.hitboxes[0].hitgroup, 3});
            }
            safe = rage_point_detail::finish_safe_points(std::move(bounds.points), settings,
                                                         record.header.origin, 0,
                                                         local.hitboxes[0].hitgroup);
        } else {
            RageHeadOcclusion occlusion{local.hitboxes[6],
                                        {record.alternatives[0].matrices[6],
                                         record.alternatives[1].matrices[6],
                                         record.alternatives[2].matrices[6]}};
            safe = generate_rage_head_safe_points(settings, center, record.header.origin,
                                                  local.hitboxes[0],
                                                  std::span<const Matrix3x4, 3>(matrices.data(), 3),
                                                  &occlusion, context.trigonometry);
        }
        result.insert(result.end(), safe.begin(), safe.end());
    }
}
float safe_multiplier(const ScanContext& context, const ScanPolicy& policy, std::int32_t health,
                      const BallisticEntityInfo& info, const BallisticQuery& bullet,
                      const scan_detail::ProjectedPoint& point) {
    if (context.weapon_id == 31)
        return 0.0f;
    const auto delta = rage_point_detail::subtract(point.position, context.origin);
    const auto distance =
        std::sqrt((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]);
    auto damage = float(std::pow(double(bullet.range_modifier), double(distance * 0.002f)) *
                        double(bullet.base_damage));
    if (hitgroup_armored(info.armor, info.helmet, point.hitgroup))
        damage = (bullet.armor_ratio * 0.5f) * damage;
    const auto integer = _mm_cvttss_si32(_mm_set_ss(damage));
    const auto shots = rage_detail::shots_to_kill(health, integer);
    const auto required =
        maximum_number(float(policy.minimum_damage), float(health) / float(shots));
    return damage == 0.0f ? rage_detail::hitgroup_multipliers[std::uint32_t(point.hitgroup) & 15U]
                          : required / damage;
}
}
namespace scan_detail {
RageSpreadBasis spread_basis(const RageVector& axis) noexcept {
    const auto basis = rage_point_detail::basis_from_axis(axis);
    return {axis, basis.side, basis.upper};
}
RageHitchance normal_chance(const ScanContext& context, void* player, const Geometry& geometry,
                            const RageSpreadBasis& basis, float range, std::int32_t hitgroup,
                            float minimum) {
    const auto index = engine::invoke<std::int32_t>(static_cast<std::byte*>(player) + 8, 10);
    (void)context.players.get(std::uint32_t(index));
    return evaluate_rage_hitchance(
        {context.origin, basis, range, geometry.primary, context.record_count, hitgroup, minimum},
        context.samples, context.box_clipper);
}
ProjectedPoint project(const ScanContext& context, const Geometry& geometry,
                       const RageVector& point, float range) {
    ProjectedPoint result;
    const auto delta = rage_point_detail::subtract(point, context.origin);
    result.direction = rage_point_detail::normalize(
        delta, std::sqrt((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]));
    const auto scale = range / (rage_point_detail::length(result.direction) + 0x1p-23f);
    const RageVector extended{result.direction[0] * scale, result.direction[1] * scale,
                              result.direction[2] * scale};
    const auto intersection =
        intersect_scan_hitboxes({context.origin, extended}, geometry.primary, context.box_clipper);
    if (!intersection.found)
        return result;
    result.found = true;
    result.hitbox = std::int32_t(intersection.hitbox);
    result.hitgroup = geometry.primary[intersection.hitbox].hitgroup;
    for (std::size_t axis = 0; axis != 3; ++axis)
        result.position[axis] = extended[axis] * intersection.fraction + context.origin[axis];
    return result;
}
float minimum_multiplier(const ScanPolicy& policy, std::int32_t health, std::int32_t damage,
                         std::int32_t hitgroup, std::int32_t weapon_id) noexcept {
    if (weapon_id == 31)
        return 0.0f;
    const auto multiplier = rage_detail::hitgroup_multipliers[std::uint32_t(hitgroup) & 15U];
    const auto base = float(damage) / multiplier;
    const auto required =
        maximum_number(float(policy.minimum_damage),
                       float(health) / float(rage_detail::shots_to_kill(health, damage)));
    return base == 0.0f ? multiplier : required / base;
}
}
namespace {
void scan_point(ScanContext& context, const ScanPolicy& policy, TargetCandidate& candidate,
                const lagcomp::LagRecord& record, void* player, unsigned descriptor_flags,
                const scan_detail::Geometry& geometry, const RagePointRequirements& requirements,
                const BallisticEntityInfo& info, BallisticQuery& bullet,
                RagePointAdmissionState& admission, std::uint32_t& ballistic_evaluations,
                const RageAimPoint& descriptor, std::vector<TargetPoint>& accepted,
                PerfectPoints* perfect) {
    TargetPoint point{};
    point.hitbox = point.hitgroup = -1;
    // trace_ballistic_bullet resets the mutable query fields for every ray.
    const auto projected =
        scan_detail::project(context, geometry, descriptor.position, bullet.range);
    auto flags = descriptor.flags | descriptor_flags;
    // A regular descriptor may also lie in the overlap of all three poses.
    if (policy.hit_first && (record.header.flags & 0x80U)) flags |= 1U;
    if (projected.found && projected.hitgroup == descriptor.hitgroup) {
        bool safe = true;
        if (flags & 1U) {
            const auto minimum =
                safe_multiplier(context, policy, candidate.health, info, bullet, projected);
            RageVector direction;
            for (std::size_t axis = 0; axis != 3; ++axis)
                direction[axis] = bullet.range * projected.direction[axis];
            safe = geometry.is_point_safe({context.origin, direction}, projected.hitgroup,
                                          minimum, context.box_clipper);
        }
        if (safe) {
            anti_aim::TargetTraceFilter native_filter(
                context.trace_filter_vtable, context.trace_entities, 0x600400bU, 0x600400bU,
                float(policy.minimum_damage) /
                    rage_detail::hitgroup_multipliers[std::uint32_t(projected.hitgroup) & 15U]);
            const auto filter = native_filter.binding();
            trace_ballistic_bullet(context.ballistics, context.source, context.origin,
                                   projected.position, filter, bullet);
            if (_mm_cvttss_si32(_mm_set_ss(bullet.damage)) > 0) {
                point.position = descriptor.position;
                point.damage = final_bullet_damage(bullet.damage, bullet.armor_ratio,
                                                   std::bit_cast<std::int32_t>(bullet.reserved),
                                                   bullet.weapon_id, projected.hitgroup,
                                                   info.armor, info.helmet);
                point.hitbox = projected.hitbox;
                point.hitgroup = projected.hitgroup;
                point.flags = flags;
                point.chance = 1.0f;
                if (bullet.flags & 2U) {
                    const auto index = candidate.entity_index & 63U;
                    context.target_mask[index >> 5] |= 1U << (index & 31U);
                }
                ++ballistic_evaluations;
                if ((policy.hit_first || (context.configuration_flags & 0x10U)) &&
                    point.damage >= policy.minimum_damage) {
                    const auto minimum =
                        scan_detail::minimum_multiplier(policy, candidate.health, point.damage,
                                                        point.hitgroup, context.weapon_id);
                    const auto basis = scan_detail::spread_basis(projected.direction);
                    const auto chance =
                        (flags & 1U)
                            ? evaluate_scan_safe_hitchance({context.origin, basis, bullet.range,
                                                            point.hitgroup, minimum,
                                                            geometry.views(), policy.hit_first ?
                                                                std::span<const RageScanHitbox>(geometry.primary) :
                                                                std::span<const RageScanHitbox>{},
                                                            policy.hit_first ? policy.minimum_chance : 0.f},
                                                           context.samples, context.box_clipper)
                            : scan_detail::normal_chance(context, player,
                                                         geometry, basis, bullet.range,
                                                         point.hitgroup, minimum);
                    if (policy.hit_first)
                        point.chance = chance.fraction;
                    else
                        candidate.primary.chance = chance.fraction;
                }
                if (!policy.hit_first)
                    point.priority = rage_point_priority(
                        {point.damage, point.hitgroup, point.flags, point.chance, 0}, requirements);
            }
        }
    }
    RagePointScore score{point.damage, point.hitgroup, point.flags, point.chance,
                         point.priority};
    admission.evaluation_flags = context.configuration_flags;
    if (admit_rage_point(score, requirements, admission, descriptor.position,
                         descriptor.flags)) {
        point.reference_position = admission.reference.position;
        point.reference_damage = admission.reference.damage;
        point.descriptor_weight = descriptor.scale;
        accepted.push_back(point);
        if (perfect) perfect->observe(point);
    }
    context.configuration_flags = admission.evaluation_flags;
}
}
void scan_detail::scan_deferred_points(ScanContext& context, ScanResult& result,
                                       TargetCandidate& candidate, const lagcomp::LagRecord& record,
                                       std::uint32_t& ballistic_evaluations) {
    if (result.deferred.empty() || !result.matches(record, result.target)) return;
    lagcomp::HistoryProfileScope profile(lagcomp::HistoryStage::scan);
    const auto& policy = result.policy;
    const RagePointRequirements requirements{candidate.health, policy.minimum_damage,
                                             policy.minimum_chance, policy.prefer_body};
    const auto info = context.ballistics.entity_info(
        BallisticEntity(reinterpret_cast<std::uintptr_t>(result.target)));
    auto bullet = prepare_target_bullet(context.weapon, context.weapon_item_offset,
                                        context.allow_penetration);
    for (const auto& saved : result.deferred) {
        if (saved.restore_reference) result.admission.reference = saved.reference;
        scan_point(context, policy, candidate, record, result.target, result.descriptor_flags,
                   result.geometry, requirements, info, bullet, result.admission, ballistic_evaluations,
                   saved.point, result.accepted, nullptr);
    }
    result.deferred.clear();
}
void scan_candidate(ScanContext& context, ScanRequest& request) {
    lagcomp::HistoryProfileScope profile(lagcomp::HistoryStage::scan);
    auto& evaluation = request.evaluation;
    auto& candidate = evaluation.candidate;
    const auto& policy = evaluation.policy;
    auto* result = request.buffers ? &request.buffers->results[candidate.entity_index & 63U] : nullptr;
    if (result) result->reset();
    scan_detail::Model temporary;
    auto& local = request.buffers ? request.buffers->models[candidate.entity_index & 63U] : temporary;
    if (!scan_detail::load_model(request.target_player, context.model_offsets, local) ||
        local.hitboxes.size() < 19) return;
    if (local.rotations.empty())
        prepare_hitbox_rotations(local.hitboxes, context.trigonometry, local.rotations);
    scan_detail::Geometry temporary_geometry;
    auto& geometry = result ? result->geometry : temporary_geometry;
    if (result) {
        result->target = request.target_player;
        result->header = local.header;
        result->descriptors = local.descriptors;
    }
    geometry.has_extra_alternatives = false;
    const auto transform = [&](const HitboxMatrices& matrices, auto& output) {
        transform_scan_hitboxes(local.hitboxes, matrices, local.rotations, output);
    };
    transform(evaluation.record.matrices, geometry.primary);
    if (geometry.primary.size() < 19) return;
    for (std::size_t i = 0; i != 3; ++i) {
        if (evaluation.record.header.flags & 0x80U)
            transform(evaluation.record.alternatives[i].matrices, geometry.alternatives[i]);
        else
            geometry.alternatives[i].clear();
    }
    animation::BoneModelDescription bone_model{};
    bone_model.studio_header = local.header != nullptr;
    bone_model.hitbox_bones = local.bones;
    const ScanHypothesisContext hypothesis_context{context.players, context.preparation,
                                                   context.hypothesis_offsets, bone_model,
                                                   context.update_attachments};
    ScanHypothesisMatrices additional;
    std::array<Matrix3x4, 256> attachment_scratch;
    const bool extra = build_optional_scan_hypotheses(
        hypothesis_context, request.target_player, candidate.entity_index, evaluation.record,
        evaluation.source_record, policy.additional_hypotheses, policy.hitboxes.safe, additional,
        attachment_scratch);
    if (extra && !geometry.primary.empty() && policy.hitboxes.safe) {
        for (std::size_t i = 0; i != 3; ++i) {
            transform(additional[0][i], geometry.extra_alternatives[i]);
            transform(additional[2][i], geometry.extra_alternatives[i + 3]);
        }
        geometry.has_extra_alternatives = true;
    }
    // Valid scanner models provide the nineteen records referenced by the
    //native generation traversal, even when only a subset is enabled.
    const auto target = request.target_entity;
    const auto info = context.ballistics.entity_info(target);
    auto bullet = prepare_target_bullet(context.weapon, context.weapon_item_offset,
                                        context.allow_penetration);
    std::vector<RageAimPoint> temporary_points, temporary_extra;
    auto& points = request.buffers ? request.buffers->points : temporary_points;
    auto& extras = request.buffers ? request.buffers->extra : temporary_extra;
    descriptors(context, policy, evaluation.record, local, geometry, extra ? &additional : nullptr,
                points, extras);
    const RagePointRequirements requirements{candidate.health, policy.minimum_damage,
                                             policy.minimum_chance, policy.prefer_body};
    RagePointAdmissionState admission{{{}, 0},
                                      (policy.body_disabler_reasons & 6U) ? 0xffefffffU
                                                                          : 0xffffffffU,
                                      context.configuration_flags,
                                      policy.body_disabler_reasons};
    std::vector<TargetPoint> temporary_accepted;
    auto& accepted = result ? result->accepted : temporary_accepted;
    PerfectPoints perfect;
    for (const auto& descriptor : points) {
        if (policy.hit_first && perfect.full_for(descriptor.flags | request.descriptor_flags)) {
            // The first three points can still fail the full path or spread check.
            // Defer this work until that actually happens, retaining the native reference.
            if (result) result->deferred.push_back(
                {descriptor, admission.reference, !perfect.full_for(0)});
            continue;
        }
        scan_point(context, policy, candidate, evaluation.record, request.target_player,
                   request.descriptor_flags, geometry, requirements, info, bullet, admission,
                   evaluation.ballistic_evaluations, descriptor, accepted,
                   policy.hit_first ? &perfect : nullptr);
    }
    if (result) {
        result->admission = admission;
        result->policy = policy;
        result->descriptor_flags = request.descriptor_flags;
    }
    candidate.prefer_body = policy.prefer_body;
    candidate.prefer_safe = policy.prefer_safe;
    candidate.target_state_flags = evaluation.record.header.flags;
    candidate.weapon_priority_enabled = (evaluation.record.header.player_flags & 1U) != 0;
    if (policy.hit_first)
        select_hit_points(candidate, accepted, policy.minimum_chance);
    else
        select_target_points(candidate, accepted, admission.priority_mask);
    if (!policy.hit_first && candidate.primary.damage && (candidate.primary.flags & 2U)) {
        scan_detail::refine(context, policy, candidate.health, request.target_player, target,
                            geometry, candidate.primary);
        if (candidate.flags & 8U) {
            if (candidate.alternate_first.flags & 2U)
                scan_detail::refine(context, policy, candidate.health, request.target_player,
                                    target, geometry, candidate.alternate_first);
            if ((candidate.flags & 0x10U) && (candidate.alternate_second.flags & 2U))
                scan_detail::refine(context, policy, candidate.health, request.target_player,
                                    target, geometry, candidate.alternate_second);
        }
    }
    if (!candidate.primary.damage)
        return;
    if (!policy.hit_first && scan_detail::teammate_blocks(context, candidate.primary.position)) {
        reset_scan_point(candidate.primary);
        return;
    }
    if (!policy.hit_first) {
        TargetBatch batch;
        batch.candidates[0] = &candidate;
        batch.count = 1;
        recalculate_target_priorities(batch, context.targeting);
    }
    std::atomic_ref(request.completed[request.ordinal >> 5])
        .fetch_or(1U << (request.ordinal & 31U), std::memory_order_seq_cst);
}
}
