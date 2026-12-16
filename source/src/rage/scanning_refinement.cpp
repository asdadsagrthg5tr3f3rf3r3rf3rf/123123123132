#include "scanning_detail.hpp"
#include "skeet/anti_aim/targets.hpp"
#include "skeet/engine/interface_call.hpp"
#include "../rage_point_math.hpp"
#include "../rage_math.hpp"
#include <algorithm>
#include <cmath>
#include <immintrin.h>

namespace skeet::rage::scan_detail {
bool wall_path_allows_shot(const ScanContext& context, const TargetCandidate& candidate,
                           const lagcomp::LagRecord& record, std::int32_t minimum_damage,
                           bool verify_pose) {
    const auto delta = rage_point_detail::subtract(candidate.primary.position, context.origin);
    if (delta == RageVector{} ||
        !std::all_of(delta.begin(), delta.end(), [](float axis) { return std::isfinite(axis); }))
        return false;

    constexpr std::uint32_t mask = 0x600400bU;
    BallisticFilter filter{nullptr, 0, mask, mask, 1.0f, BallisticFilterKind::reject_players};
    context.ballistics.bind_source(filter, context.source);
    context.ballistics.bind_last_hit(filter, 0);
    BallisticTrace trace;
    context.ballistics.trace_ray({{context.origin, delta, true}, mask, filter.kind, &filter,
                                  context.source, 0}, trace);
    const bool clear = trace.fraction == 1.0f && !trace.start_solid && !trace.all_solid;
    if (clear && !verify_pose) return true;
    if (verify_pose && teammate_blocks(context, candidate.primary.position)) return false;
    if (trace.start_solid || trace.all_solid || !context.weapon)
        return false;

    auto* target = engine::invoke<void*>(context.targeting.entity_list, 3, candidate.entity_index);
    if (!target)
        return false;
    auto bullet = prepare_target_bullet(context.weapon, context.weapon_item_offset,
                                        context.allow_penetration);
    if (!(bullet.range > 0.0f) || !std::isfinite(bullet.range))
        return false;
    const auto* cached = verify_pose ? context.comparison : nullptr;
    Model local;
    Geometry fresh;
    if (cached) {
        if (!cached->matches(record, target) ||
            !same_scan_model(target, context.model_offsets, *cached)) return false;
    } else {
        local = model(target, context.model_offsets);
        fresh.primary = prepare_rage_scan_hitboxes(local.hitboxes, record.matrices,
                                                    context.trigonometry);
    }
    const auto& geometry = cached ? cached->geometry : fresh;
    const auto hit = project(context, geometry, candidate.primary.position, bullet.range);
    if (!hit.found || hit.hitgroup != candidate.primary.hitgroup)
        return false;

    if (verify_pose) {
        if (geometry.primary.size() < 19 || hit.hitbox != candidate.primary.hitbox) return false;
        if (record.header.flags & 0x80U) {
            if (!(candidate.primary.flags & 1U)) return false;
            if (!cached)
                for (std::size_t i = 0; i < fresh.alternatives.size(); ++i)
                    fresh.alternatives[i] = prepare_rage_scan_hitboxes(
                        local.hitboxes, record.alternatives[i].matrices, context.trigonometry);
            auto direction = hit.direction;
            for (float& axis : direction) axis *= bullet.range;
            if (!rage_point_safe({context.origin, direction}, hit.hitgroup,
                    rage_detail::hitgroup_multipliers[std::uint32_t(hit.hitgroup) & 15U],
                    geometry.views(), context.box_clipper))
                return false;
        }
        // Even a clear ray needs a fresh damage estimate after movement.
    }
    filter.require_confirmed_path = true;
    if (trace_ballistic_bullet(context.ballistics, context.source, context.origin, hit.position,
                              filter, bullet) <= 0)
        return false;
    const auto target_entity = BallisticEntity(reinterpret_cast<std::uintptr_t>(target));
    const auto info = context.ballistics.entity_info(target_entity);
    const auto damage = final_bullet_damage(bullet.damage, bullet.armor_ratio,
                                           std::bit_cast<std::int32_t>(bullet.reserved),
                                           bullet.weapon_id, hit.hitgroup, info.armor, info.helmet);
    return damage >= std::max(1, minimum_damage);
}

void refine(const ScanContext& context, const ScanPolicy& policy, std::int32_t health, void* player,
            BallisticEntity target, const Geometry& geometry, TargetPoint& point) {
    const auto original = point.position;
    const auto reference = point.reference_position;
    const auto damage = point.damage;
    const auto shots = rage_detail::shots_to_kill(health, damage);
    const bool enforce_safe = (point.flags & 1U) != 0;
    const float safe_multiplier =
        enforce_safe ? minimum_multiplier(policy, health, damage, point.hitgroup, context.weapon_id)
                     : 0.0f;
    const auto point_remains_safe = [&](const ProjectedPoint& candidate_hit, float range) {
        if (!enforce_safe)
            return true;
        const RageVector scaled{candidate_hit.direction[0] * range,
                                candidate_hit.direction[1] * range,
                                candidate_hit.direction[2] * range};
        return geometry.is_point_safe({context.origin, scaled}, candidate_hit.hitgroup,
                                      safe_multiplier, context.box_clipper);
    };
    float fraction = 0.5f;
    auto reference_damage = point.reference_damage;
    bool interpolate = rage_detail::shots_to_kill(health, reference_damage) == shots;
    if (!interpolate) {
        float lower = 0.0f, upper = 1.0f;
        reference_damage = 0;
        auto bullet = prepare_target_bullet(context.weapon, context.weapon_item_offset,
                                            context.allow_penetration);
        const auto difference = rage_point_detail::subtract(original, reference);
        for (unsigned iteration = 0; iteration != 4; ++iteration) {
            const auto midpoint = (upper + lower) * 0.5f;
            const RageVector candidate{difference[0] * midpoint + reference[0],
                                       difference[1] * midpoint + reference[1],
                                       difference[2] * midpoint + reference[2]};
            const auto hit = project(context, geometry, candidate, bullet.range);
            bool keep = false;
            if (hit.found &&
                rage_detail::hitgroup_multipliers[std::uint32_t(hit.hitgroup) & 15U] >=
                    rage_detail::hitgroup_multipliers[std::uint32_t(point.hitgroup) & 15U] &&
                point_remains_safe(hit, bullet.range)) {
                anti_aim::TargetTraceFilter native_filter(context.trace_filter_vtable,
                                                          context.trace_entities, 0x600400bU,
                                                          0x600400bU, 1.0f);
                const auto filter = native_filter.binding();
                trace_ballistic_bullet(context.ballistics, context.source, context.origin,
                                       hit.position, filter, bullet);
                if (_mm_cvttss_si32(_mm_set_ss(bullet.damage)) != 0) {
                    const auto info = context.ballistics.entity_info(target);
                    const auto trial = final_bullet_damage(
                        bullet.damage, bullet.armor_ratio,
                        std::bit_cast<std::int32_t>(bullet.reserved), bullet.weapon_id,
                        hit.hitgroup, info.armor, info.helmet);
                    if (trial != 0 && trial >= policy.minimum_damage &&
                        rage_detail::shots_to_kill(health, trial) <= shots) {
                        reference_damage = trial;
                        keep = true;
                    }
                }
            }
            if (keep)
                upper = midpoint;
            else
                lower = midpoint;
        }
        if (upper != 1.0f) {
            fraction = (upper + 1.0f) * 0.5f;
            interpolate = true;
        }
    }
    const auto bullet = prepare_target_bullet(context.weapon, context.weapon_item_offset,
                                              context.allow_penetration);
    if (interpolate) {
        RageVector trial_point;
        for (std::size_t axis = 0; axis != 3; ++axis)
            trial_point[axis] = (original[axis] - reference[axis]) * fraction + reference[axis];
        const auto trial = project(context, geometry, trial_point, bullet.range);
        if (trial.found && trial.hitgroup == point.hitgroup &&
            point_remains_safe(trial, bullet.range)) {
            point.position = trial_point;
            point.hitbox = trial.hitbox;
            point.descriptor_weight *= fraction;
            point.damage = _mm_cvttss_si32(_mm_set_ss(
                (float(damage) - float(reference_damage)) * fraction + float(reference_damage)));
        }
    }
    const auto minimum =
        minimum_multiplier(policy, health, point.damage, point.hitgroup, context.weapon_id);
    const auto delta = rage_point_detail::subtract(point.position, context.origin);
    const auto axis = rage_point_detail::normalize(
        delta, std::sqrt((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]));
    const auto basis = spread_basis(axis);
    const auto chance =
        (point.flags & 1U)
            ? evaluate_scan_safe_hitchance(
                  {context.origin, basis, bullet.range, point.hitgroup, minimum, geometry.views()},
                  context.samples, context.box_clipper)
            : normal_chance(context, player, geometry, basis, bullet.range, point.hitgroup,
                            minimum);
    point.chance = chance.fraction;
}
}
