#include "skeet/client_menu.hpp"
#include "skeet/esp/config.hpp"
#include "config_binding.hpp"
#include <algorithm>

namespace skeet::ui {
using namespace menu_detail;
namespace {
constexpr Requirement player_esp_settings[] = {
    {esp::player_font_style_hash, ConfigType::integer},
    {0x45D9D2AC, ConfigType::boolean},
    {0xC410C5D3, ConfigType::boolean}, {0xCFF9EBAD, ConfigType::boolean},
    {0x4D243E0D, ConfigType::color},   {0x49733D3C, ConfigType::boolean},
    {0xD2E84B64, ConfigType::color},   {0xA1C152A1, ConfigType::boolean},
    {0x25FEB6C1, ConfigType::color},   {0x084A8B33, ConfigType::boolean},
    {0xBB3FDF6A, ConfigType::boolean}, {0x6A874B2C, ConfigType::boolean},
    {0xC93AF4B5, ConfigType::boolean}, {0xC93AF4B6, ConfigType::color},
    {0x00F64778, ConfigType::color},   {0x43F02F68, ConfigType::boolean},
    {0x8BEC37F4, ConfigType::color},   {0x0F6D81D5, ConfigType::boolean},
    {0xB1D008B7, ConfigType::boolean}, {0xECE872CB, ConfigType::color},
    {0x9C345DFA, ConfigType::boolean}, {0x69C9D9F2, ConfigType::boolean},
    {0x535095F5, ConfigType::boolean}, {0x7451E155, ConfigType::color},
    {0xE9CC8B95, ConfigType::boolean}, {0xE20F6035, ConfigType::color},
    {0xE8D2A207, ConfigType::boolean}, {0x7E3B4C1B, ConfigType::color},
    {0x1DE914E6, ConfigType::boolean}, {0x745EFA1E, ConfigType::color},
    {0x53970838, ConfigType::boolean}, {0x523E4B35, ConfigType::boolean},
    {0x0E995F95, ConfigType::color},   {0x95A660AB, ConfigType::boolean},
    {0x7D18A71F, ConfigType::color},   {0x4564BFC7, ConfigType::integer},
    {0x09CBEDAE, ConfigType::integer},
};
}

// An ordinary category keeps the original, config-bound widgets and color picker.
// It is placed in front of the regular panels and only participates while open.
class FlagPopup final : public Category {
public:
    Rectangle trigger{};
    FlagPopup(Tab& tab, WidgetIdentities& ids,
              std::u16string_view title = u"Flag settings")
        : Category(&tab, title, {0, 1, 0, 1}, 30, false, ids) {
        visible = false;
        resizable = movable = false;
    }
    void reset_input() override {
        // Focus moves from this panel to a clicked child on mouse-down.
        // Do not clear that child's held state during that transition.
        if (visible) hovered = false;
        else Category::reset_input();
    }
    bool mouse(const InputMessage& message, Point cursor) override {
        if (Category::mouse(message, cursor)) return true;
        if (message.message == 0x201 && !hit_test(cursor) && !contains(trigger, cursor)) {
            set_visible(false);
            reset_children();
            return false;
        }
        return hit_test(cursor) && (message.message == 0x201 || message.message == 0x202 ||
                                    message.message == 0x20a);
    }
    bool keyboard(const InputMessage& message) override {
        if (!visible) return false;
        if (message.message == 0x100 && message.parameter == 0x1b) {
            set_visible(false);
            reset_children();
            return true;
        }
        return Category::keyboard(message);
    }
};

class FlagColor final : public ColorPicker {
public:
    using ColorPicker::ColorPicker;
    void on_layout() override {
        // Keep the color editor on screen even for the lower flag rows.
        const float scale = find_menu()->scale;
        const auto tint = scale_size({150, 150}, scale);
        const auto hue = scale_size({15, 150}, scale);
        const auto alpha = scale_size({150, 10}, scale);
        tint_bounds = {5, geometry.bounds.height + 5, tint.x, tint.y};
        hue_bounds = {tint.x + 10, geometry.bounds.height + 5, hue.x, hue.y};
        alpha_bounds = {5, geometry.bounds.height + tint.y + 10, alpha.x, alpha.y};
        picker_bounds = {0, geometry.bounds.height, tint.x + hue.x + 15,
                         alpha_bounds.y + alpha_bounds.height + 5 - geometry.bounds.height};
        const auto& area = static_cast<Category*>(parent)->geometry.bounds;
        const auto& screen = owning_tab(this)->menu_geometry.size;
        const int dx = std::min(0, screen.x - 8 - (area.x + geometry.bounds.x + picker_bounds.width));
        const int dy = std::min(0, screen.y - 8 - (area.y + geometry.bounds.y + picker_bounds.y + picker_bounds.height));
        for (auto* rect : {&tint_bounds, &hue_bounds, &alpha_bounds, &picker_bounds}) {
            rect->x += dx; rect->y += dy;
        }
    }
};

// This selector fills its popup instead of inheriting the tab's slider width.
class FontCombo final : public ComboBox {
public:
    using ComboBox::ComboBox;
    void on_layout() override {
        const auto& panel = *static_cast<Category*>(parent);
        geometry.bounds.x = panel.padding;
        geometry.bounds.width = std::max(0, panel.geometry.bounds.width - 2 * panel.padding);
        update_scroll();
    }
    void resize(const SliderMetrics&) override { on_layout(); }
};

class FlagGear final : public Widget {
public:
    Category& popup;
    Category* other_popup;
    int popup_height, popup_width;
    bool pressed = false;
    FlagGear(Widget* owner, Category& popup_, WidgetIdentities& ids,
             Category* other = nullptr, int height = 315, int width = 220)
        : Widget(owner, u"ESP settings gear", 2, false, ids), popup(popup_),
          other_popup(other), popup_height(height), popup_width(width) {
        enabled = true; focusable = false; inline_element = true;
        geometry.default_size = {14, 14}; geometry.bounds.width = 14; geometry.bounds.height = 14;
    }
    void on_layout() override {
        const auto& panel = *static_cast<Category*>(parent);
        // Align the centre with the 17px ColorPicker swatches on other rows.
        const auto scale = find_menu()->scale;
        const auto swatch = round_layout_coordinate(17.0f * scale);
        const auto offset = round_layout_coordinate(20.0f * scale);
        geometry.bounds.x = panel.geometry.bounds.width - panel.padding * 2 + offset - swatch
                          + (swatch - geometry.bounds.width) / 2
                          + round_layout_coordinate(2.0f * scale);
    }
    void reset_input() override { pressed = false; hovered = false; }
    bool mouse(const InputMessage& msg, Point cursor) override {
        if (msg.message == 0x200) hovered = hit_test(cursor);
        if (msg.message == 0x201 && hit_test(cursor)) { pressed = true; return true; }
        if (msg.message == 0x202 && pressed) {
            const bool click = hit_test(cursor); pressed = false;
            if (click) {
                if (popup.visible) { popup.set_visible(false); popup.reset_children(); }
                else {
                    if (other_popup) {
                        other_popup->set_visible(false);
                        other_popup->reset_children();
                    }
                    auto& tab = *owning_tab(this);
                    const auto& panel = static_cast<Category*>(parent)->geometry.bounds;
                    const float scale = find_menu()->scale;
                    const int w = round_layout_coordinate(popup_width * scale);
                    const int h = round_layout_coordinate(popup_height * scale);
                    auto& b = popup.geometry.bounds;
                    b.width = std::min(w, tab.menu_geometry.size.x - 20);
                    b.height = std::min(h, tab.menu_geometry.size.y - 20);
                    b.x = std::clamp(panel.x + geometry.bounds.x + geometry.bounds.width + 5,
                                     10, std::max(10, tab.menu_geometry.size.x - b.width - 10));
                    b.y = std::clamp(panel.y + geometry.bounds.y - (static_cast<Category*>(parent)->scroll.enabled ? static_cast<Category*>(parent)->scroll.position : 0),
                                     10, std::max(10, tab.menu_geometry.size.y - b.height - 10));
                    static_cast<FlagPopup&>(popup).trigger = {panel.x + geometry.bounds.x,
                        panel.y + geometry.bounds.y - (static_cast<Category*>(parent)->scroll.enabled ? static_cast<Category*>(parent)->scroll.position : 0),
                        geometry.bounds.width, geometry.bounds.height};
                    popup.set_visible(true); popup.reflow(); popup.request_focus();
                }
            }
            return true;
        }
        return false;
    }
    void draw(RenderQueue& q, Point o, std::uint32_t) const override {
        const auto& b = geometry.bounds;
        const int x = o.x + b.x, y = o.y + b.y;
        // Antialiased gear mask, matching the menu's former settings icon.
        // Drawing the shape avoids relying on the private-use U+E115 font.
        static constexpr std::string_view mask =
        "000000000000000000000000000000000000"
        "000000000000000111111000000000000000"
        "000000000000000deeeed000000000000000"
        "000000000000000dffffd000000000000000"
        "000000002000001dffffd100000200000000"
        "00000004e900000dffffd000009e40000000"
        "0000004eff90027effffe72009ffe4000000"
        "000004effff99ffffffffff99ffffe400000"
        "00002ffffffffffffffffffffffffff20000"
        "000019ffffffffffffffffffffffff910000"
        "0000009ffffffffffffffffffffff9000000"
        "00000009ffffffffffffffffffff90000000"
        "00000009fffffffb6446bfffffff90000000"
        "0000002fffffff60000006fffffff2000000"
        "0000107ffffff6000000006ffffff7010000"
        "01ddddefffffc0000000000cfffffedddd10"
        "01ffffffffff600000000006ffffffffff10"
        "01efffffffff400000000004fffffffffe10"
        "01efffffffff400000000004fffffffffe10"
        "01ffffffffff600000000006ffffffffff10"
        "01ddddefffffc0000000000cfffffedddd10"
        "0000107ffffff6000000006ffffff7010000"
        "0000002fffffff60000006fffffff2000000"
        "00000009fffffffb6446bfffffff90000000"
        "00000009ffffffffffffffffffff90000000"
        "0000009ffffffffffffffffffffff9000000"
        "000019ffffffffffffffffffffffff910000"
        "00002ffffffffffffffffffffffffff20000"
        "000004effff99ffffffffff99ffffe400000"
        "0000004eff90027effffe72009ffe4000000"
        "00000004e900000dffffd000009e40000000"
        "000000002000001dffffd100000200000000"
        "000000000000000dffffd000000000000000"
        "000000000000000deeeed000000000000000"
        "000000000000000111111000000000000000"
        "000000000000000000000000000000000000";
        static_assert(mask.size() == 36 * 36);
        const int size = std::min(b.width, b.height);
        const int foreground = hovered || popup.visible ? 222 : 160;
        constexpr int background = 0x17;
        auto coverage = [&](int px, int py) {
            if (px < 0 || py < 0 || px >= 36 || py >= 36) return 0;
            const char ch = mask[py * 36 + px];
            return ch <= '9' ? ch - '0' : ch - 'a' + 10;
        };
        for (int row = 0; row < size; ++row) {
            const float sy = (row + 0.5f) * 36 / size - 0.5f;
            const int y0 = sy < 0 ? -1 : int(sy);
            const float fy = sy - y0;
            auto shade = [&](int col) {
                const float sx = (col + 0.5f) * 36 / size - 0.5f;
                const int x0 = sx < 0 ? -1 : int(sx);
                const float fx = sx - x0;
                const float top = (1 - fx) * coverage(x0, y0) + fx * coverage(x0 + 1, y0);
                const float bottom = (1 - fx) * coverage(x0, y0 + 1) + fx * coverage(x0 + 1, y0 + 1);
                const int alpha = int((1 - fy) * top + fy * bottom + 0.5f);
                return background + (foreground - background) * alpha / 15;
            };
            for (int first = 0; first < size;) {
                const int gray = shade(first);
                int end = first + 1;
                while (end < size && shade(end) == gray) ++end;
                if (gray != background)
                    q.rectangle({x + first, y + row, end - first, 1,
                                 0xff000000u | (std::uint32_t(gray) * 0x010101u)});
                first = end;
            }
        }
    }
};

PlayerEspMenu::PlayerEspMenu(Tab& tab, ConfigRegistries& settings, WidgetIdentities& identities)
    : tab_(tab), category_(&tab, u"Player ESP", {0, 12, 0, 13}, 17, true, identities) {
    require_settings(settings, player_esp_settings);
    storage_.reserve(std::size(player_esp_settings) + 1 + 2 * esp::player_flag_count);
    bindings_.reserve(std::size(player_esp_settings) + 1 + 2 * esp::player_flag_count);
    auto checkbox = [&](std::uint32_t hash, std::u16string_view label) -> Checkbox& {
        return add<Checkbox>(category_, hash, label, value<BooleanConfig>(settings, hash),
                             identities);
    };
    auto color = [&](std::uint32_t hash) -> ColorPicker& {
        return add<ColorPicker>(category_, hash, value<ColorConfig>(settings, hash), identities);
    };
    flag_popup_ = std::make_unique<FlagPopup>(tab, identities);
    font_popup_ = std::make_unique<FlagPopup>(tab, identities, u"ESP font");
    add<Label>(category_, 0, u"Font settings", identities);
    // One 20px selector with the category's 20px top/bottom padding.
    add<FlagGear>(category_, 0, *font_popup_, identities, flag_popup_.get(), 60, 154);
    auto& font = add<FontCombo>(*font_popup_, esp::player_font_style_hash, u"Font",
        value<IntegerConfig>(settings, esp::player_font_style_hash), true, identities);
    font.set_options({{u"Default", 0}, {u"Console", 1}, {u"Bold", 2}});
    // Persist and expose this value as part of Player ESP, as for flag controls.
    // presents() keeps it out of the parent panel's visual/input layout.
    category_.elements.push_back(&font);
    checkbox(0x45D9D2AC, u"Teammates");
    checkbox(0xC410C5D3, u"Dormant");
    checkbox(0xCFF9EBAD, u"Bounding box");
    color(0x4D243E0D);
    checkbox(0x49733D3C, u"Health bar");
    color(0xD2E84B64);
    checkbox(0xA1C152A1, u"Name");
    color(0x25FEB6C1);
    checkbox(0x084A8B33, u"Flags");
    add<FlagGear>(category_, 0, *flag_popup_, identities, font_popup_.get());
    checkbox(0xBB3FDF6A, u"Weapon text");
    checkbox(0x6A874B2C, u"Weapon icon");
    color(0x00F64778);
    checkbox(0xC93AF4B5, u"Show nades");
    color(0xC93AF4B6);
    checkbox(0x43F02F68, u"Ammo");
    color(0x8BEC37F4);
    checkbox(0x0F6D81D5, u"Distance");
    checkbox(0xB1D008B7, u"Glow");
    color(0xECE872CB);
    checkbox(0x9C345DFA, u"Hit marker");
    checkbox(0x69C9D9F2, u"Hit marker sound");
    checkbox(0x535095F5, u"Visualize aimbot");
    color(0x7451E155);
    checkbox(0xE9CC8B95, u"Visualize aimbot (safe point)");
    color(0xE20F6035);
    checkbox(0xE8D2A207, u"Visualize sounds");
    color(0x7E3B4C1B);
    checkbox(0x1DE914E6, u"Line of sight");
    color(0x745EFA1E);
    checkbox(0x53970838, u"Money");
    checkbox(0x523E4B35, u"Skeleton");
    color(0x0E995F95);
    auto& arrow = checkbox(0x95A660AB, u"Out of FOV arrow");
    color(0x7D18A71F);
    arrow_size_ =
        &add<Slider>(category_, 0x4564BFC7, u"", 1, 30, value<IntegerConfig>(settings, 0x4564BFC7),
                     true, 0x780070u, 1.0f, identities);
    arrow_size_->set_visible(false);
    arrow_distance_ =
        &add<Slider>(category_, 0x09CBEDAE, u"", 1, 100, value<IntegerConfig>(settings, 0x09CBEDAE),
                     true, 0x25u, 1.0f, identities);
    arrow_distance_->set_visible(false);
    constexpr std::array<std::u16string_view, esp::player_flag_count> flag_names{
        u"H", u"K", u"HK", u"ZOOM", u"BLIND", u"RELOAD", u"C4", u"VIP",
        u"DEFUSE", u"FD", u"PIN", u"HIT", u"O", u"X", u"X (red)"};
    for (std::size_t i = 0; i < flag_names.size(); ++i) {
        auto& flag = add<Checkbox>(*flag_popup_, esp::player_flag_enabled_hash + i, flag_names[i],
                      value<BooleanConfig>(settings, esp::player_flag_enabled_hash + i), identities);
        auto& color = add<FlagColor>(*flag_popup_, esp::player_flag_color_hash + i,
                       value<ColorConfig>(settings, esp::player_flag_color_hash + i), identities);
        // Preserve Player ESP category-based config and script lookups; these
        // controls are presented only by the popup, not the parent panel.
        category_.elements.push_back(&flag);
        category_.elements.push_back(&color);
    }
    tab.categories.insert(tab.categories.begin(), flag_popup_.get());
    tab.categories.insert(tab.categories.begin(), font_popup_.get());
    arrow.callbacks.push_back({this, arrow_visibility_changed}); // 0x4335BD4D
    tab.categories.push_back(&category_);
}
PlayerEspMenu::~PlayerEspMenu() {
    std::erase(tab_.categories, &category_);
    std::erase(tab_.categories, flag_popup_.get());
    std::erase(tab_.categories, font_popup_.get());
}

void PlayerEspMenu::close_flag_settings() {
    flag_popup_->set_visible(false);
    flag_popup_->reset_children();
    font_popup_->set_visible(false);
    font_popup_->reset_children();
}

void PlayerEspMenu::arrow_visibility_changed(void* context, Widget& source) { // 0x43330832
    auto& self = *static_cast<PlayerEspMenu*>(context);
    auto& checkbox = static_cast<Checkbox&>(source);
    const auto visible = checkbox.value && *checkbox.value != 0;
    self.arrow_size_->set_visible(visible);
    self.arrow_distance_->set_visible(visible);
}

} // namespace skeet::ui
