#pragma once
#include "skeet/core.hpp"
#include "skeet/esp/model_color_config.hpp"
#include <algorithm>
#include <string_view>
namespace skeet::ui {
inline int preview_idle_priority(std::string_view label, std::string_view activity, bool lobby,
                                 std::string_view model) noexcept {
    const auto name = model.substr(model.find_last_of('/') + 1);
    const bool ct = name.starts_with("ctm_");
    const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? char(c + 32) : c; };
    const auto has = [&](std::string_view word) {
        const auto matches = [&](std::string_view text) {
            return std::search(text.begin(), text.end(), word.begin(), word.end(),
                               [&](char a, char b) { return lower(a) == b; }) != text.end();
        };
        return matches(label) || matches(activity);
    };
    const auto equals = [&](std::string_view expected) {
        return label.size() == expected.size() &&
               std::equal(label.begin(), label.end(), expected.begin(),
                          [&](char a, char b) { return lower(a) == b; });
    };
    // Panorama's characteranims.js lists a separate CT SSG 08 idle. The T
    // loadout uses the standard rifle idle unless a dedicated one is available.
    if (!has("idle") || has("turn") || has("walk") || has("crouch") || has("adjust") ||
        has("reload") || has("inspect") || has("pistol") || has("knife") || has("lookat") ||
        has("weightshift") || has("shrug"))
        return -1;
    if (lobby) {
        if (ct && equals("ct_loadout_rifle_ssg08_idle"))
            return 500;
        if (!ct && equals("t_loadout_rifle02_idle"))
            return 400;
        if ((ct && label.starts_with("t_")) || (!ct && label.starts_with("ct_")))
            return -1;
        if (has("ssg08") && has("idle"))
            return 450;
    }
    if (lobby && has("rifle") &&
        (has("ak47") || has("aug") || has("g3sg") || has("galil") || has("m4") || has("famas")))
        return -1;
    const int base = has("uiplayer") || has("lobby") || has("menu") ? 100 : 0;
    if (has("ssg08") || has("ssg_08"))
        return base + 50;
    if (has("snip") || has("scout") || has("awp"))
        return base + 40;
    if (has("rifle"))
        return base + 30;
    return lobby || base || label == "idle" ? base + 10 : -1;
}
struct PreviewLayout {
    Rectangle viewport;
    int flags_top, flags_bottom, line_height, rows;
    Rectangle fit(Rectangle box) const noexcept {
        const int w = std::clamp(box.width, 1, viewport.width);
        const int h = std::clamp(box.height, 1, viewport.height);
        return {std::clamp(box.x, viewport.x, viewport.x + viewport.width - w),
                std::clamp(box.y, viewport.y, viewport.y + viewport.height - h), w, h};
    }
    int side_y(int y) const noexcept {
        return std::clamp(y, flags_top, std::max(flags_top, flags_bottom - rows * line_height));
    }
};
inline PreviewLayout preview_layout(Rectangle panel, Rectangle button, int left, int widest,
                                    int above, int below, int rows, int line) noexcept {
    const int top = button.y + button.height + 5, bottom = panel.y + panel.height - 9;
    const int x = panel.x + 8 + left;
    const int width = std::max(1, panel.x + panel.width - 12 - widest - x);
    const int height = std::max(1, bottom - top - above - below);
    const int spacing = std::max(1, std::min(line, (bottom - top) / std::max(1, rows)));
    return {{x, top + above, width, height}, top, bottom, spacing, rows};
}
inline std::uint32_t preview_tint(const esp::OccludedModelColorGroup& model,
                                  bool visible) noexcept {
    // Read the active config on each draw, including when a preset changes
    // while the mouse is over a tab. Do not retain picker or material colors.
    if (visible)
        return model.enabled.value ? model.primary_color.value : 0xffffffffu;
    return model.behind_wall.value ? model.behind_wall_color.value : 0xffffffffu;
}
}
