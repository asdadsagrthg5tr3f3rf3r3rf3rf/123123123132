#include "skeet/esp/world_engine.hpp"
#include "skeet/effects/glow.hpp"
#include "skeet/engine/interface_call.hpp"
#include "world_engine_detail.hpp"
#include <algorithm>
#include <bit>
#include <numbers>

#pragma STDC FENV_ACCESS ON

namespace skeet::esp {
using namespace world_detail;
namespace {
constexpr float smoke_duration = 18.f, inferno_duration = 7.f;
constexpr float smoke_world_radius = 144.f, fire_cell_radius = 60.f;
float ease(float fraction) {
    const auto t = std::clamp(fraction, 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}
float effect_age(std::int32_t now, std::int32_t start, float interval) {
    return float(detail::sub(now, start)) * interval;
}
struct RadiusVertex {
    float x{}, y{};
    std::uint32_t color{};
};
static_assert(sizeof(RadiusVertex) == 12);
struct RadiusRing {
    float radius, opacity;
};
struct ProjectedRadiusVertex {
    RadiusVertex vertex;
    bool valid = false;
};
ProjectedRadiusVertex project_radius(const Projection& projection, Vector3 position,
                                     std::uint32_t color) {
    const auto& m = projection.matrix;
    const auto depth = m[12] * position.x + m[13] * position.y + m[14] * position.z + m[15];
    if (!(depth > 0.01f))
        return {};
    const auto x = (m[0] * position.x + m[1] * position.y + m[2] * position.z + m[3]) / depth;
    const auto y = (m[4] * position.x + m[5] * position.y + m[6] * position.z + m[7]) / depth;
    if (!std::isfinite(x) || !std::isfinite(y))
        return {};
    return {{(1.f + x) * projection.horizontal_scale, (1.f - y) * projection.vertical_scale, color},
            true};
}

template <std::size_t Segments, std::size_t RingCount>
void draw_radius(ui::RenderQueue& queue, const Projection& projection, Vector3 origin,
                 const std::array<RadiusRing, RingCount>& rings, std::uint32_t rgb) {
    std::array<std::array<ProjectedRadiusVertex, Segments>, RingCount> points;
    origin.z += 2.f;
    for (std::size_t sector = 0; sector < Segments; ++sector) {
        const auto angle = 2.f * std::numbers::pi_v<float> * float(sector) / float(Segments);
        const auto x = std::cos(angle), y = std::sin(angle);
        for (std::size_t ring = 0; ring < RingCount; ++ring) {
            const auto& band = rings[ring];
            const auto alpha = static_cast<std::uint32_t>(band.opacity * 255.f + 0.5f);
            points[ring][sector] = project_radius(
                projection, {origin.x + band.radius * x, origin.y + band.radius * y, origin.z},
                rgb | (alpha << 24));
        }
    }

    std::array<RadiusVertex, Segments * (2 * RingCount - 3) * 3> mesh;
    std::uint32_t count = 0;
    const auto triangle = [&](auto a, auto b, auto c) {
        if (!a.valid || !b.valid || !c.valid)
            return;
        mesh[count++] = a.vertex;
        mesh[count++] = b.vertex;
        mesh[count++] = c.vertex;
    };
    for (std::size_t sector = 0; sector < Segments; ++sector) {
        const auto next = (sector + 1) % Segments;
        triangle(points[0][sector], points[1][sector], points[1][next]);
        for (std::size_t ring = 1; ring + 1 < RingCount; ++ring) {
            triangle(points[ring][sector], points[ring + 1][sector], points[ring + 1][next]);
            triangle(points[ring][sector], points[ring + 1][next], points[ring][next]);
        }
    }
    constexpr std::uint32_t vertices_per_command = 768;
    for (std::uint32_t offset = 0; offset < count; offset += vertices_per_command) {
        const auto batch_count = std::min(vertices_per_command, count - offset);
        const auto bytes = static_cast<std::uint32_t>(batch_count * sizeof(RadiusVertex));
        auto* payload = queue.append(7, bytes + 4);
        std::memcpy(payload, &batch_count, sizeof batch_count);
        std::memcpy(payload + 4, mesh.data() + offset, bytes);
    }
}
}
void WorldEntityEngine::draw_molotov_radius(ui::RenderQueue& queue, const Projection& projection,
                                            void* entity) {
    const auto start = field<std::int32_t>(entity, bindings_.offsets.inferno_start_tick);
    const auto age = effect_age(bindings_.current_tick, start, bindings_.tick_interval);
    const auto now = float(bindings_.current_tick) * bindings_.tick_interval;
    std::erase_if(inferno_visuals_, [now](const auto& entry) {
        return entry.second.last_seen > now || now - entry.second.last_seen > inferno_duration;
    });
    if (start <= 0 || !std::isfinite(age) || age < 0.f || age >= inferno_duration)
        return;
    auto& visual = inferno_visuals_[entity];
    if (visual.start_tick != start)
        visual = {start, now, {}};
    visual.last_seen = now;
    const auto active_cells = bindings_.queries.grenades().fire_cells(entity);
    const auto fade = ease((inferno_duration - age) / 0.35f);
    const auto same_cell = [](Vector3 a, Vector3 b) { return squared(a, b) < 0.25f; };
    std::erase_if(visual.cells, [&](const auto& cell) {
        return std::none_of(active_cells.begin(), active_cells.end(),
                            [&](Vector3 point) { return same_cell(point, cell.position); });
    });
    for (const auto& point : active_cells) {
        auto cell = std::find_if(visual.cells.begin(), visual.cells.end(), [&](const auto& cached) {
            return same_cell(cached.position, point);
        });
        if (cell == visual.cells.end()) {
            visual.cells.push_back({point, now});
            continue;
        }
        const auto growth = ease((now - cell->first_seen) / 0.45f);
        if (growth <= 0.f)
            continue;
        const auto radius = fire_cell_radius * growth;
        const auto opacity = growth * fade;
        const std::array bands{
            RadiusRing{0.f, 0.37f * opacity}, RadiusRing{radius * 0.68f, 0.31f * opacity},
            RadiusRing{radius * 0.93f, 0.17f * opacity}, RadiusRing{radius, 0.f}};
        draw_radius<24>(queue, projection, point, bands, 0x002f82ffu);
    }
}
void WorldEntityEngine::inferno(ui::RenderQueue& queue, EspFrameOwner& owner,
                                const EspFrameContext& frame, RuntimePlayer& view, void* entity) {
    if (!bindings_.suspended && (frame.grenade_config.radius_options.value & molotov_radius_option))
        draw_molotov_radius(queue, frame.draw.projection, entity);
    auto* const viewer = view.engine_entity;
    //43393ECC starts with this unused network index query, even when the
    // following friendly-fire/owner-team gate suppresses the label entirely.
    engine::invoke<std::int32_t>(static_cast<std::byte*>(entity) + 8, 10);
    if (convar_integer(bindings_.friendly_fire) == 0) {
        // Complete433B1A30: resolve the same8D1BD8D0 owner handle used by
        // dropped entities, only after the ConVar's parent chain reads zero.
        const auto handle = field<std::uint32_t>(entity, bindings_.offsets.owner_handle);
        if (handle != UINT32_MAX) {
            auto* thrower = bindings_.queries.grenades().by_handle(handle);
            if (thrower && field<std::int32_t>(thrower, bindings_.offsets.team) ==
                               field<std::int32_t>(viewer, bindings_.offsets.team))
                return;
        }
    }
    grenade(queue, owner, frame, entity);
}
void WorldEntityEngine::grenade(ui::RenderQueue& queue, EspFrameOwner& owner,
                                const EspFrameContext& frame, void* entity) {
    const auto& config = frame.grenade_config;
    if (!config.entities.value && !(config.radius_options.value & smoke_radius_option))
        return;
    const auto type = static_cast<std::int32_t>(client_class_index(entity));
    const auto& classes = owner.grenade_classes;
    const auto& offsets = bindings_.offsets;
    if (!bindings_.suspended && type == classes.smoke_projectile &&
        (config.radius_options.value & smoke_radius_option) &&
        field<std::uint8_t>(entity, offsets.smoke_active)) {
        const auto start = field<std::int32_t>(entity, offsets.smoke_start_tick);
        const auto age = effect_age(bindings_.current_tick, start, bindings_.tick_interval);
        if (start > 0 && age > 0.f && age < smoke_duration) {
            const auto growth = ease(age / 0.8f);
            const auto radius = smoke_world_radius * growth;
            const auto opacity = growth * ease((smoke_duration - age) / 0.6f);
            const std::array bands{
                RadiusRing{0.f, 0.025f * opacity}, RadiusRing{radius * 0.55f, 0.17f * opacity},
                RadiusRing{radius * 0.85f, 0.59f * opacity}, RadiusRing{radius, opacity},
                RadiusRing{radius + 2.f * growth, 0.f}};
            draw_radius<72>(queue, frame.draw.projection, field<Vector3>(entity, offsets.origin),
                            bands, 0x00ffd79du);
        }
    }
    if (!config.entities.value)
        return;
    std::u16string_view label;
    if (type == classes.base_projectile) {
        const auto damage = field<float>(entity, offsets.grenade_damage);
        if (damage == 350.0f && field<float>(entity, offsets.grenade_radius) == 99.0f) {
            if (field<std::int32_t>(entity, offsets.explosion_effect_tick) != 0)
                return;
            label = owner.grenade_labels.explosive;
        } else {
            if (damage != 100.0f || field<float>(entity, offsets.grenade_radius) != 100.0f)
                return;
            label = owner.grenade_labels.flash;
        }
    } else if (type == classes.smoke_projectile)
        label = owner.grenade_labels.smoke;
    else if (type == classes.decoy_projectile)
        label = owner.grenade_labels.decoy;
    else if (type == classes.molotov_projectile || type == classes.inferno)
        label = owner.grenade_labels.fire;
    else
        label = owner.grenade_labels.other;
    Point screen;
    if (!project_point(frame.draw.projection, field<Vector3>(entity, offsets.origin), screen))
        return;
    std::uint32_t color = 0xC8FFFFFFu;
    if (!bindings_.suspended) {
        if (type != classes.inferno && frame.glow && frame.glow->registry) {
            const auto index = field<std::int32_t>(entity, offsets.glow_index);
            if (index != -1) {
                const auto packed = config.entity_color.value;
                constexpr float scale = 0.0039215688593685626983642578125f;
                effects::update_glow(*frame.glow, entity, static_cast<std::uint32_t>(index),
                                     {float(packed & 255) * scale,
                                      float((packed >> 8) & 255) * scale,
                                      float((packed >> 16) & 255) * scale, 1.0f});
            }
        }
        float duration = 0.0f;
        std::int32_t elapsed = 0;
        if (type == classes.smoke_projectile && field<std::uint8_t>(entity, offsets.smoke_active)) {
            duration = 18.0f;
            elapsed = detail::sub(bindings_.current_tick,
                                  field<std::int32_t>(entity, offsets.smoke_start_tick));
        } else if (type == classes.inferno) {
            duration = 7.0f;
            elapsed = detail::sub(bindings_.current_tick,
                                  field<std::int32_t>(entity, offsets.inferno_start_tick));
        }
        if (duration != 0.0f) {
            const float fraction = (duration - float(elapsed) * bindings_.tick_interval) / duration;
            const auto bounded = detail::sse_min(detail::sse_max(fraction, 0.1f), 1.0f);
            const auto alpha =
                std::bit_cast<std::uint32_t>(std::sqrt(bounded) * 255.0f + 8388608.0f) & 255u;
            color = (alpha << 24) | 0xFFFFFFu;
        }
    }
    queue.text(screen.x, detail::add(screen.y, 12), color, 0x14, 0, label);
}
} // namespace skeet::esp
