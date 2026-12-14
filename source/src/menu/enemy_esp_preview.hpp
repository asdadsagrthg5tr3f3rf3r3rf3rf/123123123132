#pragma once
#include "skeet/esp/hitbox_highlight.hpp"
#include "skeet/esp/model_color_config.hpp"
#include "skeet/esp/player_overlay.hpp"
#include "skeet/esp/skeleton.hpp"
#include "skeet/esp/text_style.hpp"
#include "skeet/esp/weapon_icon.hpp"
#include "skeet/menu/enemy_esp_preview_3d.hpp"
#include "skeet/menu/window_render.hpp"
#include "skeet/menu_window.hpp"
#include "skeet/render/icon_cache.hpp"
#include "skeet/render/radial_disc.hpp"
#include <algorithm>
#include <cmath>
#include "skeet/text_metrics.hpp"
#include "skeet/menu/preview_layout.hpp"

namespace skeet::ui {
struct EnemyEspPreview {
    bool visible = true;
    bool dragging = false;
    int hover = -1, pressed = -1;
    std::int32_t drag_x = 0;
    float user_yaw_offset = 0.0f;
    Rectangle panel{}, buttons[2]{};
    EnemyEspPreview3D model_3d;

    void shutdown(RendererContainer* renderer = nullptr) noexcept {
        dragging = false;
        model_3d.shutdown(renderer);
    }
    void reset_input() noexcept {
        hover = pressed = -1;
        dragging = false;
    }

    void layout(const MenuWindow& window, Point screen) {
        const float scale =
            std::min({window.input.scale, float(screen.x) / 232.f, float(screen.y) / 318.f});
        const int w = std::max(1, round_layout_coordinate(226.f * scale));
        const int h = std::max(1, round_layout_coordinate(308.f * scale));
        const int right = window.position.x + window.geometry.size.x + 6;
        int x = right;
        if (right + w > screen.x && window.position.x >= w + 6)
            x = window.position.x - w - 6;
        panel = {std::clamp(x, 0, std::max(0, screen.x - w)),
                 std::clamp(window.position.y, 0, std::max(0, screen.y - h)), w, h};
        const int inset = std::max(7, round_layout_coordinate(10.f * scale));
        const int button_width = (w - inset * 2 - 4) / 2;
        for (int i = 0; i < 2; ++i)
            buttons[i] = {panel.x + inset + i * (button_width + 4), panel.y + inset + 2,
                          button_width, std::max(18, round_layout_coordinate(22.f * scale))};
    }

    bool input(const InputMessage& msg, Point cursor) {
        if (msg.message >= 0x200 && msg.message <= 0x205)
            hover = contains(buttons[0], cursor) ? 0 : contains(buttons[1], cursor) ? 1 : -1;
        if (msg.message == 0x202 && pressed >= 0) {
            pressed = -1;
            return true;
        }
        if (msg.message == 0x202 && dragging) {
            dragging = false;
            return true;
        }
        if (msg.message == 0x200 && dragging) {
            user_yaw_offset = std::remainder(user_yaw_offset + float(cursor.x - drag_x) * 0.9f, 360.0f);
            drag_x = cursor.x;
            return true;
        }
        if (msg.message < 0x200 || msg.message > 0x205 || !contains(panel, cursor))
            return false;
        if (msg.message == 0x204) {
            dragging = false;
            user_yaw_offset = 0.0f;
            return true;
        }
        if (msg.message == 0x201) {
            if (contains(buttons[0], cursor)) {
                pressed = 0;
                visible = true;
                return true;
            }
            if (contains(buttons[1], cursor)) {
                pressed = 1;
                visible = false;
                return true;
            }
            dragging = true;
            drag_x = cursor.x;
        }
        return true;
    }

    static float preview_sin(float x) noexcept {
        return std::sin(x);
    }
    static float preview_cos(float x) noexcept {
        return std::cos(x);
    }

    void draw(RenderQueue& q, std::uint32_t accent, const esp::PlayerEspSettings& settings,
              const esp::OccludedModelColorGroup& model, IconCache& icons,
              const EnemyEspPreviewEngine& preview_engine, RendererContainer& renderer) {
        const auto& c = settings.player;
        const auto depth = q.get_depth();
        if (panel.width < 32 || panel.height < 50 || !q.fonts)
            return;
        const auto bounds = q.get_bounds();
        const bool scissor = q.is_bounds_reset();
        q.set_bounds({panel.x, panel.y, panel.width, panel.height});
        q.reset_bounds(true);
        q.set_depth(0.45f);
        const WindowRenderState frame_state{panel, UINT32_MAX};
        draw_window_frame(q, frame_state);
        draw_window_accent(q, frame_state);
        for (int i = 0; i < 2; ++i) {
            const auto& b = buttons[i];
            const bool active = visible == (i == 0);
            const bool hot = i == hover && !dragging, down = hot && pressed == i;
            const auto upper = down     ? 0xff191919u
                               : hot    ? 0xff454545u
                               : active ? 0xff393939u
                                        : 0xff303030u;
            const auto lower = down ? 0xff303030u : hot ? 0xff303030u : 0xff202020u;
            q.vertical_gradient({b.x, b.y, b.width, b.height, upper, lower});
            q.rectangle_outline({b.x, b.y, b.width, b.height, hot ? 0xff717171u : 0xff444444u}, 1);
            if (active)
                q.rectangle({b.x + 1, b.y + b.height - 2, b.width - 2, 1, accent});
            q.text(b.x + b.width / 2, b.y + b.height / 2 + int(down), 0xffc7c7c7u, 0x18, b.width,
                   i == 0 ? u"Visible" : u"Invisible");
        }

        const float scale = float(panel.height) / 308.f;
        esp::ScopedPlayerEspFont preview_font(q, c);
        const auto flags = esp::default_flag_entries();
        constexpr std::uint32_t sample_flags = UINT32_MAX;
        const int small = std::max(1, esp::player_text_height(q, 4));
        int rows = settings.money.value ? 1 : 0;
        int widest = rows ? measure_text(q, u"$3200", 4).x : 0;
        if (c.flags.value) {
            for (std::size_t i = 0; i < esp::player_flag_count; ++i) {
                if (!(flags[i].mask & sample_flags) || !c.flag_enabled[i].value)
                    continue;
                ++rows;
                widest = std::max(widest, measure_text(q, flags[i].text, 4).x);
            }
        }
        const int above =
            (c.name.value ? esp::player_text_height(q, 0) + 2 : 0) + (c.show_nades.value ? 19 : 0);
        const int below = (c.ammo.value ? 8 : 0) +
                          (int(bool(c.distance.value)) + int(bool(c.weapon_text.value))) * small +
                          (c.weapon_icon.value ? 22 : 0) + 4;
        const int left = c.health_bar.value ? 10 + measure_text(q, u"73", 4).x / 2 : 3;
        const auto area =
            preview_layout(panel, buttons[0], left, widest, above, below, rows, small);
        const auto viewport = area.viewport;
        const auto tint = preview_tint(model, visible);

        const auto preview3d = model_3d.render(preview_engine, renderer, viewport, q.screen(),
                                               visible, user_yaw_offset, c, model);

        const auto p = [&](int x, int y) {
            return Point{panel.x + round_layout_coordinate(x * scale),
                         panel.y + round_layout_coordinate(y * scale)};
        };

        Rectangle box{};
        Point hit_center{};
        const float anim_time = preview3d.animation_time;

        if (preview3d.ready && preview3d.texture_index != UINT32_MAX) {
            // 1. Real animated 3D CS:GO character (opaque blit matching 0x0c0c0c background).
            q.texture({viewport.x, viewport.y, preview3d.texture_index, tint, 0, 0,
                       viewport.width, viewport.height, 3u, 1.0f});

            // 3. Real 1-to-1 Skeleton ESP from live 3D C_MergedMDL bone transforms.
            if (c.skeleton.value && !preview3d.skeleton_bones.empty() &&
                !preview3d.bone_transforms.empty())
                esp::draw_skeleton(q, preview3d.projection, preview3d.skeleton_bones,
                                   preview3d.bone_transforms, c.skeleton_color.value);

            // 4. Real 3D Line of Sight from eye bone along character facing yaw.
            if (c.line_of_sight.value && preview3d.has_eye) {
                Point eye_start{}, eye_finish{};
                if (esp::project_point(preview3d.projection, preview3d.eye_origin, eye_start) &&
                    esp::project_point(preview3d.projection, preview3d.eye_end, eye_finish))
                    q.line({eye_start.x, eye_start.y, eye_finish.x, eye_finish.y,
                            c.sight_color.value});
            }

            // 5. Real 1-to-1 12-gon gradient hitbox capsules (matches hitbox_highlight.cpp).
            const auto& aim = settings.aimbot_visualization;
            const RageTrigonometry trig{&EnemyEspPreview::preview_sin,
                                        &EnemyEspPreview::preview_cos};
            if (aim.enabled.value && preview3d.has_head_capsule)
                esp::draw_capsule_highlight(q, preview3d.projection, preview3d.camera_origin,
                                            preview3d.head_capsule, aim.color.value, trig);
            if (aim.safe_point.value && preview3d.has_chest_capsule)
                esp::draw_capsule_highlight(q, preview3d.projection, preview3d.camera_origin,
                                            preview3d.chest_capsule, aim.safe_point_color.value,
                                            trig);

            box = preview3d.bounding_box;
            if (preview3d.has_chest_capsule) {
                const esp::Vector3 chest_mid{
                    (preview3d.chest_capsule.first[0] + preview3d.chest_capsule.second[0]) * 0.5f,
                    (preview3d.chest_capsule.first[1] + preview3d.chest_capsule.second[1]) * 0.5f,
                    (preview3d.chest_capsule.first[2] + preview3d.chest_capsule.second[2]) * 0.5f};
                if (!esp::project_point(preview3d.projection, chest_mid, hit_center))
                    hit_center = {box.x + box.width / 2, box.y + box.height / 3};
            } else {
                hit_center = {box.x + box.width / 2, box.y + box.height / 3};
            }
        } else {
            // Safe fallback if client.dll / render target is unavailable (e.g. non-live test).
            const auto top = p(58, 76), bottom = p(139, 242);
            box = {top.x, top.y, bottom.x - top.x, bottom.y - top.y};
            hit_center = p(94, 120);
            const auto joint = [&](int x, int y, float radius, std::uint32_t color) {
                const float r = radius * scale;
                const DiscRing rings[]{{std::max(0.1f, r - 0.6f), color},
                                       {r + 0.6f, color & 0x00ffffffu}};
                draw_radial_disc(q, p(x, y), rings);
            };
            struct Limb {
                int ax, ay, bx, by, width;
            };
            constexpr Limb pose[]{
                {95, 111, 85, 157, 24},  {85, 157, 75, 195, 14},   {75, 195, 68, 234, 11},
                {85, 157, 105, 193, 15}, {105, 193, 119, 235, 11}, {86, 114, 72, 139, 11},
                {72, 139, 100, 132, 9},  {103, 114, 113, 137, 11}, {113, 137, 128, 124, 8}};
            const auto limb = [&](Limb l, int extra, std::uint32_t color) {
                const auto a = p(l.ax, l.ay), b = p(l.bx, l.by);
                const float length = std::hypot(float(b.x - a.x), float(b.y - a.y));
                if (length <= 0.f)
                    return;
                const auto radius = (float(l.width) * 0.5f + extra) * scale;
                const int dx = round_layout_coordinate(float(a.y - b.y) / length * radius);
                const int dy = round_layout_coordinate(float(b.x - a.x) / length * radius);
                q.triangle({a.x + dx, a.y + dy, a.x - dx, a.y - dy, b.x + dx, b.y + dy, color});
                q.triangle({a.x - dx, a.y - dy, b.x - dx, b.y - dy, b.x + dx, b.y + dy, color});
                joint(l.bx, l.by, float(l.width) * 0.5f + extra, color);
            };
            const bool colored = visible ? model.enabled.value : model.behind_wall.value;
            const auto body =
                colored ? (visible ? model.primary_color.value : model.behind_wall_color.value)
                        : 0xff72695eu;
            const auto silhouette = [&](int extra, std::uint32_t ink) {
                for (const auto& segment : pose)
                    limb(segment, extra, ink);
                joint(95, 94, 12.f + extra, ink);
                joint(95, 107, 6.f + extra, ink);
            };
            if (c.glow.value)
                silhouette(2, c.glow_color.value);
            if (visible || colored)
                silhouette(0, body);
            if (c.skeleton.value) {
                for (const auto& segment : pose) {
                    const auto a = p(segment.ax, segment.ay), b = p(segment.bx, segment.by);
                    q.line({a.x, a.y, b.x, b.y, c.skeleton_color.value});
                }
                const auto a = p(95, 93), b = p(95, 111);
                q.line({a.x, a.y, b.x, b.y, c.skeleton_color.value});
            }
            if (c.line_of_sight.value) {
                const auto a = p(100, 94), b = p(153, 101);
                q.line({a.x, a.y, b.x, b.y, c.sight_color.value});
            }
            const auto& aim = settings.aimbot_visualization;
            if (aim.enabled.value)
                joint(95, 92, 3.5f, aim.color.value);
            if (aim.safe_point.value)
                joint(89, 128, 3.5f, aim.safe_point_color.value);
        }

        // 6. Out of FOV arrow with exact in-game alpha pulse (matches offscreen.cpp).
        if (c.out_of_fov.value) {
            const int size = std::max(
                2, round_layout_coordinate(std::clamp(c.arrow_size.value, 1, 30) * scale * 0.55f));
            const auto a = p(112 - std::clamp(c.arrow_distance.value, 1, 100), 159);
            const float pulse = std::cos(anim_time * 5.0f) * 117.0f + 137.0f;
            const float alpha = float(c.arrow_color.value >> 24) / 255.0f;
            const auto pulsed = (c.arrow_color.value & 0x00ffffffu) |
                                ((std::uint32_t(std::clamp(int(pulse * alpha), 0, 255)) & 255u)
                                 << 24);
            q.triangle({a.x, a.y, a.x + size, a.y - size / 2, a.x + size, a.y + size / 2, pulsed});
        }

        // 7. Hit marker on chest.
        if (settings.hit_marker.enabled.value) {
            for (int x : {-1, 1})
                for (int y : {-1, 1}) {
                    const Point a{hit_center.x + round_layout_coordinate(3 * x * scale),
                                  hit_center.y + round_layout_coordinate(3 * y * scale)};
                    const Point b{hit_center.x + round_layout_coordinate(7 * x * scale),
                                  hit_center.y + round_layout_coordinate(7 * y * scale)};
                    q.line({a.x, a.y, b.x, b.y, 0xd2ffffffu});
                }
        }

        // 8. 1-to-1 Player ESP Overlay (matches player_draw.cpp order & fonts).
        box = area.fit(box);
        const auto cx = box.x + box.width / 2;
        const esp::OverlayInput sample{box,  73, 92, true, "Enemy", false, false, 3200, 0u,
                                       true, 8,  10, 1.f,  480.f,   0.f,   0.f,   0};
        auto layout = esp::draw_player_overlay(q, c, sample, flags);
        Point side{box.x + box.width + 3, area.side_y(box.y)};
        if (settings.money.value) {
            q.text(side.x, side.y, 0xd215c27bu, 4, 0, u"$3200");
            side.y += area.line_height;
        }
        if (c.flags.value)
            esp::draw_configured_flags(q, side, area.line_height, sample_flags, flags, c);
        auto icon_baseline = layout.baseline;
        if (c.weapon_text.value) {
            q.text(cx, layout.baseline + 6, 0xc8ffffffu, 0x14, 0, u"SSG 08");
            icon_baseline = layout.baseline + esp::player_text_height(q, 4);
        }
        if (icons.runtime_bound()) {
            const auto provider = icons.weapon_provider();
            if (c.weapon_icon.value)
                esp::draw_weapon_icon(q, provider, 40, {cx, icon_baseline + 5},
                                      c.weapon_icon_color.value);
            if (c.show_nades.value) {
                const int y = box.y - 16 - (c.name.value ? esp::player_text_height(q, 0) : 0);
                esp::draw_weapon_icon(q, provider, 44, {cx - 9, y}, c.show_nades_color.value);
                esp::draw_weapon_icon(q, provider, 45, {cx + 9, y}, c.show_nades_color.value);
            }
        }
        q.reset_bounds(scissor);
        q.set_bounds(bounds);
        q.set_depth(depth);
    }
};
} // namespace skeet::ui
