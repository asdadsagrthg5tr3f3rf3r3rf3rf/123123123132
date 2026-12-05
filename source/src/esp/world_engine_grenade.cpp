#include "skeet/esp/world_engine.hpp"
#include "skeet/effects/glow.hpp"
#include "skeet/engine/interface_call.hpp"
#include "world_engine_detail.hpp"
#include <algorithm>
#include <bit>
#include "skeet/engine/trace.hpp"
#include <numbers>

#pragma STDC FENV_ACCESS ON

namespace skeet::esp {
using namespace world_detail;
namespace {
constexpr float smoke_duration = 18.f, inferno_duration = 7.f;
constexpr float smoke_world_radius = 150.f, fire_cell_radius = 60.f;
constexpr float radius_fade_time = 0.6f;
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

void submit_mesh(ui::RenderQueue& queue, std::span<const RadiusVertex> mesh) {
    constexpr std::size_t vertices_per_command = 768;
    for (std::size_t offset = 0; offset < mesh.size(); offset += vertices_per_command) {
        const auto batch_count =
            static_cast<std::uint32_t>(std::min(vertices_per_command, mesh.size() - offset));
        const auto bytes = static_cast<std::uint32_t>(batch_count * sizeof(RadiusVertex));
        auto* payload = queue.append(7, bytes + 4);
        std::memcpy(payload, &batch_count, sizeof batch_count);
        std::memcpy(payload + 4, mesh.data() + offset, bytes);
    }
}
std::uint32_t with_alpha(std::uint32_t rgb, float alpha) {
    return rgb | (static_cast<std::uint32_t>(std::clamp(alpha, 0.f, 1.f) * 255.f + 0.5f) << 24);
}
Vector3 blend(Vector3 a, Vector3 b, float t) {
    return {std::lerp(a.x, b.x, t), std::lerp(a.y, b.y, t), std::lerp(a.z, b.z, t)};
}
void append_triangle(std::vector<RadiusVertex>& mesh, ProjectedRadiusVertex a,
                     ProjectedRadiusVertex b, ProjectedRadiusVertex c) {
    if (a.valid && b.valid && c.valid)
        mesh.insert(mesh.end(), {a.vertex, b.vertex, c.vertex});
}
void append_edge(std::vector<RadiusVertex>& mesh, ProjectedRadiusVertex a,
                 ProjectedRadiusVertex b) {
    if (!a.valid || !b.valid)
        return;
    const auto dx = b.vertex.x - a.vertex.x, dy = b.vertex.y - a.vertex.y;
    const auto length = std::hypot(dx, dy);
    if (!(length > 0.1f))
        return;
    const auto x = -dy / length * 0.6f, y = dx / length * 0.6f;
    const auto end = [&](RadiusVertex p, float sign) {
        return RadiusVertex{p.x + x * sign, p.y + y * sign, p.color};
    };
    mesh.insert(mesh.end(), {end(a.vertex, -1), end(a.vertex, 1), end(b.vertex, 1),
                             end(a.vertex, -1), end(b.vertex, 1), end(b.vertex, -1)});
}
struct FieldPoint {
    Vector3 position;
    float distance;
};
struct GrowingFire {
    Vector3 position;
    float radius;
};
void draw_fire_footprint(ui::RenderQueue& queue, const Projection& projection,
                         std::span<const GrowingFire> cells, float opacity) {
    if (cells.empty())
        return;
    constexpr float step = 7.f;
    float left = cells.front().position.x, right = left, top = cells.front().position.y,
          bottom = top;
    for (const auto& cell : cells) {
        left = std::min(left, cell.position.x - cell.radius);
        right = std::max(right, cell.position.x + cell.radius);
        top = std::min(top, cell.position.y - cell.radius);
        bottom = std::max(bottom, cell.position.y + cell.radius);
    }
    const auto extent_x = (right - left) / step, extent_y = (bottom - top) / step;
    if (!(extent_x <= 160.f && extent_y <= 160.f))
        return;
    left -= step;
    top -= step;
    const auto width = static_cast<int>(std::ceil(extent_x)) + 3;
    const auto height = static_cast<int>(std::ceil(extent_y)) + 3;
    std::vector<FieldPoint> field_points;
    field_points.reserve(std::size_t(width) * height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            FieldPoint point{{left + x * step, top + y * step, cells.front().position.z}, INFINITY};
            for (const auto& cell : cells) {
                const auto dx = point.position.x - cell.position.x,
                           dy = point.position.y - cell.position.y;
                const auto distance = std::hypot(dx, dy) - cell.radius;
                if (distance < point.distance) {
                    point.distance = distance;
                    point.position.z = cell.position.z + 2.f;
                }
            }
            field_points.push_back(point);
        }
    }
    std::vector<RadiusVertex> fill, edges;
    const auto interior = with_alpha(0x003948bau, opacity * 0.25f);
    const auto outline = with_alpha(0x00515dccu, opacity * 0.85f);
    const auto clip_triangle = [&](std::array<FieldPoint, 3> input) {
        std::array<ProjectedRadiusVertex, 4> polygon;
        std::array<ProjectedRadiusVertex, 2> boundary;
        unsigned n = 0, crossings = 0;
        for (std::size_t i = 0; i < input.size(); ++i) {
            const auto& a = input[i];
            const auto& b = input[(i + 1) % input.size()];
            const bool inside_a = a.distance <= 0.f, inside_b = b.distance <= 0.f;
            if (inside_a)
                polygon[n++] = project_radius(projection, a.position, interior);
            if (inside_a != inside_b) {
                const auto point =
                    blend(a.position, b.position, a.distance / (a.distance - b.distance));
                polygon[n++] = project_radius(projection, point, interior);
                boundary[crossings++] = project_radius(projection, point, outline);
            }
        }
        for (unsigned i = 2; i < n; ++i)
            append_triangle(fill, polygon[0], polygon[i - 1], polygon[i]);
        if (crossings == 2)
            append_edge(edges, boundary[0], boundary[1]);
    };
    for (int y = 1; y < height; ++y)
        for (int x = 1; x < width; ++x) {
            const auto i = std::size_t(y) * width + x;
            const auto a = field_points[i - width - 1], b = field_points[i - width];
            const auto c = field_points[i], d = field_points[i - 1];
            if (std::min({a.distance, b.distance, c.distance, d.distance}) > 0.f)
                continue;
            clip_triangle({a, b, c});
            clip_triangle({a, c, d});
        }
    const auto previous_depth = queue.get_depth();
    queue.set_depth(0.62f);
    submit_mesh(queue, fill);
    submit_mesh(queue, edges);
    queue.set_depth(previous_depth);
}
float smoke_lobe_growth(Vector3 center, std::span<const Vector3> boundary, std::size_t sector,
                        float growth) {
    if (growth >= 1.f)
        return 1.f;
    const auto dx = boundary[sector].x - center.x, dy = boundary[sector].y - center.y;
    const auto edge_length = std::hypot(dx, dy);
    if (!(edge_length > 0.1f))
        return 0.f;
    const auto rx = dx / edge_length, ry = dy / edge_length;
    const auto central_radius = smoke_world_radius * growth;
    float distance = central_radius * 0.72f;
    constexpr std::size_t patches = 8;
    for (std::size_t i = 0; i < patches; ++i) {
        const auto patch_growth = ease((growth - 0.18f - float(i % 3) * 0.07f) / 0.67f);
        const auto seed =
            blend(center, boundary[i * boundary.size() / patches], 0.46f * patch_growth);
        const auto px = seed.x - center.x, py = seed.y - center.y;
        const auto radius = smoke_world_radius * 0.66f * patch_growth;
        const auto along = px * rx + py * ry;
        const auto across = px * ry - py * rx;
        const auto discriminant = radius * radius - across * across;
        if (discriminant > 0.f)
            distance = std::max(distance, along + std::sqrt(discriminant));
    }
    const auto visible = std::min(distance / edge_length, 1.f);
    return std::lerp(visible, 1.f, ease((growth - 0.78f) / 0.22f));
}

float trace_world(void* trace, Vector3 start, Vector3 end) {
    engine::TraceRay ray{};
    ray.start = {start.x, start.y, start.z, 0};
    ray.delta = {end.x - start.x, end.y - start.y, end.z - start.z, 0};
    ray.is_ray = ray.swept = 1;
    engine::TraceWorldOnlyFilter filter;
    alignas(16) std::array<std::byte, engine::trace_result_size> result{};
    engine::invoke<void>(trace, 5, &ray, 0x200400Bu, &filter, result.data());
    return std::clamp(field<float>(result.data(), engine::trace_fraction_offset), 0.f, 1.f);
}
}

void WorldEntityEngine::record_flight_point(void* projectile) {
    const auto* handle = engine::invoke<const std::uint32_t*>(projectile, 2);
    if (!handle || *handle == UINT32_MAX)
        return;
    const auto position = bindings_.queries.grenades().live_origin(projectile);
    if (!std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z))
        return;
    auto& path = flight_trails_[*handle];
    const auto tick = bindings_.current_tick;
    if (!path.empty() &&
        (path.back().tick > tick || squared(position, path.back().position) > 512.f * 512.f))
        path.clear();
    if (!path.empty() &&
        (path.back().tick == tick || squared(position, path.back().position) < 0.04f))
        return;
    path.push_back({position, tick});
    if (path.size() > 2048)
        path.pop_front();
}

void WorldEntityEngine::draw_flight_trails(ui::RenderQueue& queue, const EspFrameContext& frame) {
    const auto& config = frame.grenade_config;
    if (bindings_.suspended || !config.flight_trail.value || bindings_.tick_interval <= 0.f) {
        flight_trails_.clear();
        return;
    }
    const auto duration = float(std::clamp(config.flight_trail_duration.value, 1, 10));
    const auto age = [&](const FlightPoint& point) {
        return effect_age(bindings_.current_tick, point.tick, bindings_.tick_interval);
    };
    const auto color = config.flight_trail_color.value;
    const auto hue = color & 0x00ffffffu;
    const float opacity = float(color >> 24) / 255.f;
    std::vector<RadiusVertex> halo, core;
    const auto ribbon = [](std::vector<RadiusVertex>& output, RadiusVertex a, RadiusVertex b,
                           float nx, float ny, float inner, float outer, float side,
                           bool fade_outer) {
        auto shifted = [=](RadiusVertex p, float distance) {
            p.x += nx * distance * side;
            p.y += ny * distance * side;
            return p;
        };
        auto ai = shifted(a, inner), bi = shifted(b, inner);
        auto ao = shifted(a, outer), bo = shifted(b, outer);
        if (fade_outer) {
            ao.color &= 0x00ffffffu;
            bo.color &= 0x00ffffffu;
        }
        output.insert(output.end(), {ai, ao, bo, ai, bo, bi});
    };
    for (auto trail = flight_trails_.begin(); trail != flight_trails_.end();) {
        auto& path = trail->second;
        if (!path.empty() && age(path.back()) < 0.f)
            path.clear();
        while (!path.empty() && age(path.front()) >= duration)
            path.pop_front();
        if (path.empty()) {
            trail = flight_trails_.erase(trail);
            continue;
        }
        for (std::size_t i = 1; i < path.size(); ++i) {
            if (effect_age(path[i].tick, path[i - 1].tick, bindings_.tick_interval) > 0.35f)
                continue;
            const auto render_point = [&](const FlightPoint& point) {
                const auto fade = ease((duration - age(point)) / std::min(duration, 0.65f));
                return project_radius(frame.draw.projection, point.position,
                                      with_alpha(hue, opacity * fade));
            };
            const auto a = render_point(path[i - 1]), b = render_point(path[i]);
            if (!a.valid || !b.valid)
                continue;
            const auto dx = b.vertex.x - a.vertex.x, dy = b.vertex.y - a.vertex.y;
            const auto length = std::hypot(dx, dy);
            if (!(length > 0.1f))
                continue;
            const auto nx = -dy / length, ny = dx / length;
            auto soft_a = a.vertex, soft_b = b.vertex;
            soft_a.color = with_alpha(hue, float(a.vertex.color >> 24) / 255.f * 0.34f);
            soft_b.color = with_alpha(hue, float(b.vertex.color >> 24) / 255.f * 0.34f);
            for (float side : {-1.f, 1.f}) {
                ribbon(halo, soft_a, soft_b, nx, ny, 0.8f, 5.5f, side, true);
                ribbon(core, a.vertex, b.vertex, nx, ny, 0.f, 1.f, side, false);
            }
        }
        ++trail;
    }
    const auto restore_depth = queue.get_depth();
    queue.set_depth(0.56f);
    submit_mesh(queue, halo);
    submit_mesh(queue, core);
    queue.set_depth(restore_depth);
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
    const auto fade = ease((inferno_duration - age) / radius_fade_time);
    const auto same_cell = [](Vector3 a, Vector3 b) { return squared(a, b) < 0.25f; };
    std::erase_if(visual.cells, [&](const auto& cell) {
        return std::none_of(active_cells.begin(), active_cells.end(),
                            [&](Vector3 point) { return same_cell(point, cell.position); });
    });
    std::vector<GrowingFire> footprint;
    footprint.reserve(active_cells.size());
    for (const auto& point : active_cells) {
        const auto cell =
            std::find_if(visual.cells.begin(), visual.cells.end(),
                         [&](const auto& cached) { return same_cell(cached.position, point); });
        if (cell == visual.cells.end()) {
            visual.cells.push_back({point, now});
            continue;
        }
        const float growth = ease((now - cell->first_seen) / 0.45f);
        if (growth > 0.f)
            footprint.push_back({point, fire_cell_radius * growth});
    }
    draw_fire_footprint(queue, projection, footprint, fade);
}
void WorldEntityEngine::draw_smoke_radius(ui::RenderQueue& queue, const Projection& projection,
                                          void* entity, std::int32_t start, float growth,
                                          float opacity) {
    const auto tick = bindings_.current_tick;
    std::erase_if(smoke_visuals_, [tick, this](const auto& item) {
        const auto age = effect_age(tick, item.second.start_tick, bindings_.tick_interval);
        return age < 0.f || age >= smoke_duration;
    });
    auto& smoke = smoke_visuals_[entity];
    if (smoke.start_tick != start) {
        smoke.start_tick = start;
        smoke.center = field<Vector3>(entity, bindings_.offsets.origin);
        auto* trace = bindings_.queries.grenades().bindings().engine_trace;
        const auto source = Vector3{smoke.center.x, smoke.center.y, smoke.center.z + 32.f};
        const auto ground = [&](Vector3 point) {
            const Vector3 above{point.x, point.y, source.z};
            const Vector3 below{point.x, point.y, source.z - 100.f};
            const auto hit = trace_world(trace, above, below);
            point.z = hit < 1.f ? std::lerp(above.z, below.z, hit) + 2.f : smoke.center.z + 2.f;
            return point;
        };
        if (!trace) {
            smoke_visuals_.erase(entity);
            return;
        }
        const auto original_center = smoke.center;
        smoke.center = ground(smoke.center);
        for (std::size_t i = 0; i < smoke.edge.size(); ++i) {
            const auto angle =
                2.f * std::numbers::pi_v<float> * float(i) / float(smoke.edge.size());
            const Vector3 endpoint{source.x + std::cos(angle) * smoke_world_radius,
                                   source.y + std::sin(angle) * smoke_world_radius, source.z};
            const auto limited = blend(source, endpoint, trace_world(trace, source, endpoint));
            auto boundary = ground(limited);
            if (!grenade_warning_smoke_overlap(boundary, original_center)) {
                float inside = 0.f, outside = 1.f;
                for (int step = 0; step < 5; ++step) {
                    const auto middle = (inside + outside) * 0.5f;
                    const auto candidate = ground(blend(source, limited, middle));
                    if (grenade_warning_smoke_overlap(candidate, original_center)) {
                        inside = middle;
                        boundary = candidate;
                    } else {
                        outside = middle;
                    }
                }
                if (inside == 0.f)
                    boundary = smoke.center;
            }
            smoke.edge[i] = boundary;
        }
    }
    std::vector<RadiusVertex> fill, edges;
    fill.reserve(smoke.edge.size() * 9);
    const std::uint32_t color = 0x00d78d52u;
    const auto center =
        project_radius(projection, smoke.center, with_alpha(color, opacity * 0.07f));
    for (std::size_t i = 0; i < smoke.edge.size(); ++i) {
        const auto next = (i + 1) % smoke.edge.size();
        const auto a = blend(smoke.center, smoke.edge[i],
                             smoke_lobe_growth(smoke.center, smoke.edge, i, growth));
        const auto b = blend(smoke.center, smoke.edge[next],
                             smoke_lobe_growth(smoke.center, smoke.edge, next, growth));
        const auto m = project_radius(projection, blend(smoke.center, a, 0.72f),
                                      with_alpha(color, opacity * 0.32f));
        const auto n = project_radius(projection, blend(smoke.center, b, 0.72f),
                                      with_alpha(color, opacity * 0.32f));
        const auto edge_a = project_radius(projection, a, with_alpha(color, opacity));
        const auto edge_b = project_radius(projection, b, with_alpha(color, opacity));
        append_triangle(fill, center, m, n);
        append_triangle(fill, m, edge_a, edge_b);
        append_triangle(fill, m, edge_b, n);
        append_edge(edges, edge_a, edge_b);
    }
    const auto previous_depth = queue.get_depth();
    queue.set_depth(0.62f);
    submit_mesh(queue, fill);
    submit_mesh(queue, edges);
    queue.set_depth(previous_depth);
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
    if (!config.entities.value && !config.flight_trail.value &&
        !(config.radius_options.value & smoke_radius_option))
        return;
    const auto type = static_cast<std::int32_t>(client_class_index(entity));
    const auto& classes = owner.grenade_classes;
    const auto& offsets = bindings_.offsets;
    if (!bindings_.suspended && config.flight_trail.value &&
        (type == classes.smoke_projectile || type == classes.base_projectile ||
         type == classes.decoy_projectile || type == classes.molotov_projectile) &&
        !field<std::int32_t>(entity, offsets.explosion_effect_tick) &&
        !(type == classes.smoke_projectile && field<std::uint8_t>(entity, offsets.smoke_active)))
        record_flight_point(entity);
    if (!bindings_.suspended && type == classes.smoke_projectile &&
        (config.radius_options.value & smoke_radius_option) &&
        field<std::uint8_t>(entity, offsets.smoke_active)) {
        const auto start = field<std::int32_t>(entity, offsets.smoke_start_tick);
        const auto age = effect_age(bindings_.current_tick, start, bindings_.tick_interval);
        if (start > 0 && age > 0.f && age < smoke_duration) {
            const auto growth = ease(age / 0.8f);
            const auto opacity = growth * ease((smoke_duration - age) / radius_fade_time);
            draw_smoke_radius(queue, frame.draw.projection, entity, start, growth, opacity);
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
