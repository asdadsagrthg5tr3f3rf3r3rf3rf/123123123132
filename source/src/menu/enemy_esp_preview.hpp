#pragma once
#include "skeet/esp/player_overlay.hpp"
#include "skeet/esp/model_color_config.hpp"
#include "skeet/esp/text_style.hpp"
#include "skeet/esp/weapon_icon.hpp"
#include "skeet/menu/window_render.hpp"
#include "skeet/menu_window.hpp"
#include "skeet/render/icon_cache.hpp"
#include "skeet/render/radial_disc.hpp"

namespace skeet::ui {
struct EnemyEspPreview {
    bool visible = true;
    Rectangle panel{}, buttons[2]{};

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
        if (msg.message < 0x200 || msg.message > 0x205 || !contains(panel, cursor))
            return false;
        if (msg.message == 0x201) {
            if (contains(buttons[0], cursor))
                visible = true;
            if (contains(buttons[1], cursor))
                visible = false;
        }
        return true;
    }

    void draw(RenderQueue& q, std::uint32_t accent, const esp::PlayerEspSettings& settings,
              const esp::OccludedModelColorGroup& model, IconCache& icons) const {
        const auto& c = settings.player;
        const auto depth = q.get_depth();
        if (panel.width < 32 || panel.height < 50 || !q.fonts)
            return;
        const auto bounds = q.get_bounds();
        const bool scissor = q.is_bounds_reset();
        q.set_bounds({panel.x, panel.y, panel.width, panel.height});
        q.reset_bounds(true);
        q.set_depth(0.13f);
        const WindowRenderState frame{panel, UINT32_MAX};
        draw_window_frame(q, frame);
        draw_window_accent(q, frame);
        for (int i = 0; i < 2; ++i) {
            const auto& b = buttons[i];
            const bool active = visible == (i == 0);
            q.vertical_gradient({b.x, b.y, b.width, b.height, 0xff303030u, 0xff202020u});
            q.rectangle_outline({b.x, b.y, b.width, b.height, 0xff444444u}, 1);
            q.text(b.x + b.width / 2, b.y + b.height / 2, active ? accent : 0xffc7c7c7u, 0x18,
                   b.width, i == 0 ? u"Visible" : u"Invisible");
        }
        const float scale = float(panel.height) / 308.f;
        const auto p = [&](int x, int y) {
            return Point{panel.x + round_layout_coordinate(x * scale),
                         panel.y + round_layout_coordinate(y * scale)};
        };
        const auto top = p(58, 76), bottom = p(139, 242);
        const Rectangle box{top.x, top.y, bottom.x - top.x, bottom.y - top.y};
        const auto cx = box.x + box.width / 2;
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
        if (c.visualize_sounds.value) {
            const auto feet = p(94, 235);
            Point last{feet.x + int(43 * scale), feet.y};
            for (int i = 1; i <= 48; ++i) {
                const float a = float(i) * (2.f * std::numbers::pi_v<float> / 48.f);
                Point next{feet.x + int(std::cos(a) * 43.f * scale),
                           feet.y + int(std::sin(a) * 8.f * scale)};
                q.line({last.x, last.y, next.x, next.y, c.sound_color.value});
                last = next;
            }
        }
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
        if (c.out_of_fov.value) {
            const int size = std::max(
                2, round_layout_coordinate(std::clamp(c.arrow_size.value, 1, 30) * scale * 0.55f));
            const auto a = p(112 - std::clamp(c.arrow_distance.value, 1, 100), 159);
            q.triangle({a.x, a.y, a.x + size, a.y - size / 2, a.x + size, a.y + size / 2,
                        c.arrow_color.value});
        }
        const auto& aim = settings.aimbot_visualization;
        if (aim.enabled.value)
            joint(95, 92, 3.5f, aim.color.value);
        if (aim.safe_point.value)
            joint(89, 128, 3.5f, aim.safe_point_color.value);
        if (settings.hit_marker.enabled.value) {
            for (int x : {-1, 1})
                for (int y : {-1, 1}) {
                    const auto a = p(94 + 3 * x, 120 + 3 * y), b = p(94 + 7 * x, 120 + 7 * y);
                    q.line({a.x, a.y, b.x, b.y, 0xd2ffffffu});
                }
        }
        const auto flags = esp::default_flag_entries();
        const esp::OverlayInput sample{
            box,  73,       92,   true, "Enemy", false, settings.money.value != 0,
            3200, 0x23fffu, true, 18,   30,      1.f,   480.f,
            0.f,  0.f,      0};
        auto layout = esp::draw_player_overlay(q, c, sample, flags);
        esp::ScopedPlayerEspFont font(q, c);
        if (settings.money.value && !(c.bounding_box.value || c.health_bar.value || c.name.value ||
                                      c.flags.value || c.ammo.value || c.distance.value))
            q.text(layout.side.x, layout.side.y, 0xd215c27bu, 4, 0, u"$3200");
        if (c.weapon_text.value) {
            q.text(cx, layout.baseline + 6, 0xc8ffffffu, 0x14, 0, u"AK-47");
            layout.baseline += esp::player_text_height(q, 4);
        }
        if (icons.runtime_bound()) {
            const auto provider = icons.weapon_provider();
            if (c.weapon_icon.value)
                esp::draw_weapon_icon(q, provider, 7, {cx, layout.baseline + 5},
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
}
