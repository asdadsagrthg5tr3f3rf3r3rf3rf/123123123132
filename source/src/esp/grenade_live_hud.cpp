#include "skeet/esp/warning_timer.hpp"
#include "grenade_live_detail.hpp"
#include "detail.hpp"
#include "skeet/misc/grenade_command.hpp"
#include "skeet/client/command_recapture.hpp"
#include <algorithm>
#include "skeet/render/backend.hpp"

namespace skeet::esp {
using namespace grenade_live_detail;
void GrenadeLiveScene::Storage::draw_warnings(ui::RenderQueue& queue,
                                              const GrenadeEspConfig& config,
                                              GrenadeWarningOwner& warnings) {
    const auto& b = bindings;
    const auto& o = raw.bindings().offsets;
    auto* local = b.local_player;
    if (!config.proximity_warning.value || !local ||
        field<std::uint8_t>(local, offsets.life_state)) {
        warning_animations.clear();
        return;
    }
    const auto origin = raw.live_origin(local);
    const auto interval = b.queries.environment().tick_interval;
    const auto now = (float(b.tick_count) - 1.f + b.interpolation) * interval;
    const auto visit = [&](const GrenadeWarningRecord& record, float distance,
                           float icon_distance) {
        if (!(distance < 400.f) || record.end_time <= now)
            return;
        auto& current = warning_animations
                            .try_emplace(record.handle, WarningAnimation{record, now, now, distance,
                                                                         icon_distance})
                            .first->second;
        if (current.last_seen > now || now - current.last_seen > 0.3f ||
            current.record.kind != record.kind ||
            current.record.creation_time != record.creation_time) {
            current.first_seen = now;
            current.icon_distance = icon_distance;
        } else {
            current.icon_distance = warning_timer::smooth_distance(
                current.icon_distance, icon_distance, now - current.last_seen);
        }
        current.record = record;
        current.last_seen = now;
        current.distance = distance;
    };
    for (auto& record : warnings.records) {
        auto* entity = record.handle == UINT32_MAX ? nullptr : raw.by_handle(record.handle);
        if (!entity || (field<std::uint32_t>(entity, o.effects) & 0x20u)) {
            record.handle = UINT32_MAX;
            continue;
        }
        if (record.suppressed ||
            (record.type < 2 && field<std::int32_t>(entity, o.explosion_effect_tick) != 0))
            continue;
        auto distance = std::sqrt(squared(difference(record.position, origin)));
        if (record.type == 2)
            for (const auto& cell : raw.fire_cells(entity))
                distance = std::min(distance, std::sqrt(squared(difference(cell, origin))));
        const auto icon_distance =
            record.type == 2
                ? distance
                : std::sqrt(squared(difference(field<Vector3>(entity, o.origin), origin)));
        visit(record, distance, icon_distance);
    }

    const auto highest = field<std::int32_t>(raw.bindings().entity_list, 0x24);
    for (int index = b.maximum_players + 1; index <= std::min(highest, 8191); ++index) {
        auto* entity = raw.by_index(index);
        if (!entity || raw.client_class(entity) != raw.bindings().smoke_projectile_class ||
            !field<std::uint8_t>(entity, o.smoke_active) || raw.dormant(entity))
            continue;
        const auto start = field<std::int32_t>(entity, offsets.smoke_start_tick);
        if (start <= 0 || start > b.tick_count)
            continue;
        const auto position = field<Vector3>(entity, o.origin);
        const auto handle = *engine::invoke<const std::uint32_t*>(entity, 2);
        if (handle == UINT32_MAX)
            continue;
        const auto time = float(start) * interval;
        visit({handle, position, 0.f, 3, GrenadeKind::smoke, false, time, time + 18.f},
              std::sqrt(squared(difference(position, origin))),400.f);
    }
    const auto ease = [](float t) {
        t = std::clamp(t, 0.f, 1.f);
        return t * t * (3.f - 2.f * t);
    };
    std::erase_if(warning_animations, [&](const auto& item) {
        const auto& anim = item.second;
        return now < anim.last_seen || now - anim.last_seen >= 0.25f;
    });
    for (const auto& [handle, anim] : warning_animations) {
        const auto appearing = ease((now - anim.first_seen) / 0.2f);
        const auto remaining = anim.record.end_time - now;
        const auto expiration = remaining > 0.f ? ease(remaining / 0.22f) : 0.f;
        const auto removed = ease(1.f - (now - anim.last_seen) / 0.25f);
        const auto alpha = appearing * expiration * removed;
        if (alpha <= 0.f)
            continue;
        const GrenadeWarningLiveFrame frame{local,           b.renderer,        b.tick_count,
                                            interval,        b.interpolation,   b.explosive_texture,
                                            b.fire_texture,  &b.smoke_texture,  alpha,
                                            anim.first_seen, anim.icon_distance};
        draw_grenade_warning(queue, b.projection, anim.record, anim.distance, frame);
    }
}
void GrenadeLiveScene::Storage::draw(ui::RenderQueue& queue,
                                     const misc::GrenadePredictionConfig& settings,
                                     const GrenadeEspConfig& config, GrenadeTrajectoryOwner& visual,
                                     misc::GrenadeCommandState& command,
                                     GrenadeWarningOwner& warnings) {
    auto& smooth = command.trajectory_velocity;
    const auto target = command.live_velocity;
    smooth.x += (target.x - smooth.x) * 0.2f;
    smooth.y += (target.y - smooth.y) * 0.2f;
    smooth.z += (target.z - smooth.z) * 0.2f;
    const auto& b = bindings;
    const auto& o = raw.bindings().offsets;
    if (engine::invoke<bool>(b.engine_client, 82) || engine::invoke<bool>(b.engine_client, 93) ||
        game_flag(offsets.game_player_override)) {
        warnings.records.clear();
        warning_animations.clear();
        return;
    }
    auto trajectory = [&] {
        if (!config.trajectory.value)
            return;
        auto* selected = b.local_player;
        if (selected && field<std::uint8_t>(selected, offsets.life_state) &&
            field<std::uint8_t>(selected, offsets.movement_type) == 10) {
            const auto mode = field<std::int32_t>(selected, offsets.observer_mode);
            if (mode == 4 || mode == 5) {
                const auto handle = field<std::uint32_t>(selected, offsets.observer_target);
                if (handle != 0xffffffffu) {
                    auto* observed = raw.by_handle(handle);
                    if (observed && raw.player(observed))
                        selected = observed;
                }
            }
        }
        if (!selected || field<std::uint8_t>(selected, offsets.movement_type) == 10 ||
            field<std::uint8_t>(selected, offsets.life_state))
            return;
        const auto local = selected == b.local_player;
        if (!local && std::abs(field<float>(selected, offsets.view_angles)) > 50.0f)
            return;
        const auto handle = field<std::uint32_t>(selected, offsets.active_weapon);
        if (handle == 0xffffffffu)
            return;
        auto* weapon = raw.by_handle(handle);
        if (!weapon)
            return;
        const auto kind =
            static_cast<GrenadeKind>(field<std::int16_t>(weapon, offsets.weapon_definition));
        switch (kind) {
        case GrenadeKind::flash:
        case GrenadeKind::explosive:
        case GrenadeKind::smoke:
        case GrenadeKind::molotov:
        case GrenadeKind::decoy:
        case GrenadeKind::incendiary:
        case GrenadeKind::tactical:
        case GrenadeKind::diversion:
            break;
        default:
            return;
        }
        if (local) {
            if (field<std::int32_t>(weapon, offsets.weapon_state) == 190)
                return;
        }
        if (field<float>(weapon, offsets.weapon_throw_time) > 0.0f)
            return;
        const auto strength = field<float>(weapon, offsets.weapon_strength);
        visual.path.points.clear();
        visual.path.bounces.clear();
        const auto cached = field<std::uint8_t>(selected, offsets.alternate_eye) != 0;
        Vector3 eye, velocity;
        float start_time = 0.0f;
        if (!cached) {
            velocity = field<Vector3>(selected, o.velocity);
            eye = raw.live_origin(selected);
            eye.z += grenade_player_view_height(field<float>(selected, offsets.duck_amount));
        } else {
            const auto origin = raw.live_origin(selected);
            const auto offset = field<Vector3>(selected, offsets.view_offset);
            eye = {origin.x + offset.x, origin.y + offset.y, origin.z + offset.z};
            velocity = command.trajectory_velocity;
            const auto expected = std::bit_cast<std::int32_t>(std::uint32_t(b.command_count) +
                                                              std::uint32_t(b.last_outgoing));
            if ((velocity.x * velocity.x + velocity.y * velocity.y) + velocity.z * velocity.z >=
                    80.0f &&
                command.captured_command.number == expected) {
                const auto flags = field<std::uint32_t>(selected, offsets.player_flags);
                const auto position = raw.live_origin(selected);
                MovementSimulation simulation{};
                initialize_live_movement_simulation(
                    simulation, selected, {position.x, position.y, position.z},
                    {velocity.x, velocity.y, velocity.z}, flags, 0, b.movement_capture);
                auto count =
                    truncate(float(std::ceil(0.1f / b.queries.environment().tick_interval)));
                if (command.phase4_eligible)
                    count = 2;
                while (count-- > 0)
                    simulate_live_movement_tick(simulation, b.queries.movement(),
                                                b.movement_environment, selected,
                                                command.captured_command);
                eye = {simulation.position.x, simulation.position.y,
                       simulation.position.z + simulation.view_offset_z};
                velocity = {simulation.velocity.x, simulation.velocity.y, simulation.velocity.z};
            }
            start_time = b.queries.environment().tick_interval;
        }
        if (std::sqrt((velocity.x * velocity.x + velocity.y * velocity.y) +
                      velocity.z * velocity.z) < 10.0f)
            velocity = {};
        Vector3 angles;
        engine::invoke<void>(b.engine_client, 18, &angles);
        const auto speed = engine::invoke<float>(weapon, 452);
        const auto compensate =
            field<std::uint8_t>(selected, offsets.alternate_eye) && settings.super_toss.value;
        Vector3 recoil{};
        if (compensate) {
            const auto value =
                client::capture_command_recoil(selected, offsets.recoil, b.convars.recoil_scale);
            recoil = {value[0], value[1], value[2]};
        }
        GrenadeThrowInput input{
            eye,        velocity,           angles, recoil, strength, speed, 1.0f,
            compensate, identity(selected), false};
        const auto provider = raw.provider(b.trace_flag);
        visual.launch = prepare_grenade_throw(input, provider);
        visual.state.owner_entity = identity(selected);
        simulate_grenade(visual.state, kind, visual.launch.position, visual.launch.velocity,
                         start_time, 0.0f, b.queries.environment(), provider, &b.projection,
                         &visual.path);
        finalize_grenade(visual.state, provider);
        visual.drawing_position = visual.state.position;
        GrenadeScreenPoint endpoint;
        const auto visible = project_grenade_point(b.projection, visual.drawing_position, endpoint);
        GrenadeAuxiliaryResult presentation;
        if (kind == GrenadeKind::explosive || kind == GrenadeKind::flash)
            visual.state.position.z += 1.0f;
        if (kind == GrenadeKind::explosive) {
            const auto selected_damage =
                select_damage(visual.state.position, settings.minimum_damage);
            presentation.magnitude = truncate(selected_damage.damage);
            presentation.highlight = selected_damage.reached_threshold;
            if (presentation.magnitude > 0)
                presentation.annotation = detail::decimal(presentation.magnitude) + u" dmg";
        } else {
            presentation = evaluate_grenade_auxiliary(visual.state, auxiliary_context);
        }
        if (visible && presentation.magnitude > 0 && !presentation.annotation.empty())
            queue.text(truncate(endpoint.x - 4.0f), truncate(endpoint.y - 8.0f),
                       presentation.highlight ? 0xff15c28fu : 0xc8ffffffu, 0x18, 0,
                       presentation.annotation);
        if (presentation.draw_path)
            draw_active_grenade_path(queue, config, visual.path, visible ? &endpoint : nullptr,
                                     presentation.magnitude);
    };
    trajectory();
    draw_warnings(queue, config, warnings);
}
void GrenadeLiveScene::draw_prediction(ui::RenderQueue& queue,
                                       const misc::GrenadePredictionConfig& settings,
                                       const GrenadeEspConfig& config,
                                       GrenadeTrajectoryOwner& visual,
                                       misc::GrenadeCommandState& state,
                                       GrenadeWarningOwner& warnings) {
    storage_->draw(queue, settings, config, visual, state, warnings);
}
} // namespace skeet::esp
