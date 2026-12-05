#pragma once
#include "skeet/menu/root_menu.hpp"
#include <algorithm>

namespace skeet::ui {

struct RootVisualsTab final : Tab {
    enum Page : std::size_t { players, teammates, world, hud, page_count };
    static constexpr int icon_side = 36;
    // Four-bit antialiased coverage masks rendered from vector shapes.
    static constexpr std::array<std::string_view, page_count> icons{{
        // Enemies
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000001100000000000000000000"
        "0000000000007ceec7000000000000000000"
        "00000000002cffffffc20000000000000000"
        "0000000001cffffffffc1000000000000000"
        "0000000007ffffffffff7000000000000000"
        "000000000cffffffffffc000000000000000"
        "000000001effffffffffe100000000000000"
        "000000001effffffffffe100000000000000"
        "000000000cffffffffffc000000000000000"
        "0000000007ffffffffff7000000000000000"
        "0000000001cffffffffc1000000000000000"
        "00000000002cffffffc20000000000000000"
        "0000000000007ceec7000000000000000000"
        "000000000000001100000000000000000000"
        "000000000000001100000000000000000000"
        "000000000048bdeedb840000000000000000"
        "000000005cffffffffffc500000000000000"
        "0000001affffffffffffff7048aa84000000"
        "000001bffffffffffffff93bffffffb30000"
        "00000affffffffffffffa3effdbbdffe3000"
        "00005ffffffffffffffe3dffc00016efe100"
        "0000dffffffffffffff87ffff800005ff800"
        "0004fffffffffffffff4cf97ff80000afd00"
        "0008ffffffffffffffe4ef508ff80005ff20"
        "000cffffffffffffffd4ff3008ff8003ff30"
        "000dffffffffffffffe4ef50008ff805ff20"
        "001deeeeeeeeeeeeeee4cfa00008ff79fd00"
        "000111111111111111108ff500008ffff800"
        "000000000000000000001dfe61000cffd100"
        "0000000000000000000003effdbbdffe3000"
        "00000000000000000000003bffffffb30000"
        "00000000000000000000000048aa84000000"
        "000000000000000000000000000000000000",
        // Teammates
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000001100000000000000000000"
        "0000000000007ceec7000000000000000000"
        "00000000002cffffffc20000000000000000"
        "0000000001cffffffffc1000000000000000"
        "0000000007ffffffffff7000000000000000"
        "000000000cffffffffffc000000000000000"
        "000000001effffffffffe100000000000000"
        "000000001effffffffffe100000000000000"
        "000000000cffffffffffc000000000000000"
        "0000000007ffffffffff7000000000000000"
        "0000000001cffffffffc1000000000000000"
        "00000000002cffffffc20000000000000000"
        "0000000000007ceec7000000000000000000"
        "000000000000001100000000000000000000"
        "000000000000001100000000000000000000"
        "000000000048bdeedb840000000000000000"
        "000000005cffffffffffc500000111100000"
        "0000001affffffffffffffa10007ee700000"
        "000001bffffffffffffffffb0008ff800000"
        "00000affffffffffffffffffb008ff700000"
        "00005fffffffffffffffff888208ff800000"
        "0000dffffffffffffffffe000007ff700000"
        "0004ffffffffffffffffff88887bffb78777"
        "0008ffffffffffffffffffffffffffffffff"
        "000cffffffffffffffffffffffffffffffff"
        "000dffffffffffffffffff87887bffb78777"
        "001deeeeeeeeeeeeeeeeed000007ff700000"
        "0001111111111111111111000008ff800000"
        "0000000000000000000000000007ff700000"
        "0000000000000000000000000008ff800000"
        "0000000000000000000000000007ee700000"
        "000000000000000000000000000011000000"
        "000000000000000000000000000000000000",
        // World
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000001100000000000000000"
        "000000000000159bdeedc951000000000000"
        "000000000018effffffffffd810000000000"
        "0000000006efe936effffffffd6000000000"
        "000000009fc610003cfffffffff900000000"
        "0000000afe100000019fffffffffa0000000"
        "0000009ffe100000004ffffffffff9000000"
        "000005fffe10000001effff7269dff500000"
        "00001effffb400000affff700000afe10000"
        "00008fffffffb5000369d80000001ef80000"
        "0001effffffff80000000000000004fd1000"
        "0005fffb269d700000000000000006ff5000"
        "0009fff4000000000000000000004fff9000"
        "000cffb000000000000000000001efffc000"
        "000dff300000000000000000000bffffd000"
        "001eff600000000000000000009fffffe100"
        "001efff300000000000000269dffffffe100"
        "000dfffc10000000000004ffffffffffd000"
        "000cffff9000000000000bffffffffffc000"
        "0009fffffc61000000004fffffffe7ef9000"
        "0005fffffffe93000000bffffffc23ff5000"
        "0001efffffffff200000bfffff9106fd1000"
        "00008fffffffff5000004ffffd0008f70000"
        "00001effffffff8000000bfffb000be10000"
        "000005ffffffffa0000003fff9000e600000"
        "0000009fffffffd0000006fff701b9000000"
        "0000000afffffff910003ffff32db0000000"
        "000000009fffffffc301cfffe8f900000000"
        "0000000005dffffffe59fffffe6000000000"
        "000000000018dffffffffffd810000000000"
        "000000000000159cdeedc951000000000000"
        "000000000000000001100000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000",
        // HUD
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000012210000000000000000"
        "00000000000037adeffeda73000000000000"
        "00000000005bffffffffffffb50000000000"
        "000000003bfffb84211248bfffb300000000"
        "00000007efe93000355300039eff70000000"
        "000000affb30007dffffd70003bffa000000"
        "00001bff70001cffecceffc10007ffb10000"
        "0000bfe50000cfe610016efc00005efb1000"
        "000afe400007fe30000003ef700004efa000"
        "008ff500001df6000220006fd100005ff800"
        "04ff7000003fe1008ff8001ef3000007ff40"
        "2df90000005fc002ffff200cf50000009fd2"
        "2df90000005fc002ffff200cf50000009fd2"
        "04ff7000003fe1008ff8001ef3000007ff40"
        "008ff500001df6000220006fd100005ff800"
        "000afe400007fe30000003ef700004efa000"
        "0000bfe50000cfe610016efc00005efb0000"
        "00001bff70001cffecceffc10007ffb10000"
        "000000affb30007dffffd70003bffa000000"
        "00000007efe93000355300039eff70000000"
        "000000003bfffb84211248bfffb300000000"
        "00000000005bffffffffffffb50000000000"
        "00000000000037adeffeda73000000000000"
        "000000000000000012210000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000"
        "000000000000000000000000000000000000",

    }};
    static_assert([] {
        for (auto mask : icons)
            if (mask.size() != icon_side * icon_side) return false;
        return true;
    }());

    struct Selector final : Widget {
        RootVisualsTab& tab;
        int pressed = -1, hover = -1;
        bool keyboard_focus = false;
        Selector(Category& owner, RootVisualsTab& tab_, WidgetIdentities& ids)
            : Widget(&owner, u"Visuals category", 2, false, ids), tab(tab_) {
            enabled = true;
            geometry.horizontal_offset = 0;
            geometry.default_size = {440, 50};
            geometry.bounds = {0, 0, 440, 50};
        }
        void reset_input() override { pressed = hover = -1; }
        void on_layout() override {
            const auto& panel = *static_cast<const Category*>(parent);
            geometry.bounds.x = panel.padding;
            geometry.bounds.y = std::max(0, (panel.geometry.bounds.height -
                                               geometry.bounds.height) / 2);
        }
        void resize(const SliderMetrics&) override {
            geometry.bounds.width = std::max(0, parent->geometry.bounds.width -
                                                    2 * static_cast<Category*>(parent)->padding);
            on_layout();
        }
        void dpi_changed(float scale, const SliderMetrics& metrics) override {
            resize_element(geometry, scale);
            resize(metrics);
        }
        int step() const {
            return std::max(1, std::min(geometry.bounds.width / int(page_count),
                                       round_layout_coordinate(find_menu()->scale * 85.0f)));
        }
        int row_offset(int stride) const {
            (void)stride;
            return 0;
        }
        int index(Point cursor) const {
            if (geometry.bounds.width < int(page_count) || !hit_test(cursor))
                return -1;
            const int stride = step();
            const int x = cursor.x - geometry.bounds.x - row_offset(stride);
            if (x < 0 || x >= stride * int(page_count))
                return -1;
            return x / stride;
        }
        bool mouse(const InputMessage& message, Point cursor) override {
            const int target = index(cursor);
            if (message.message == 0x200)
                hover = target;
            if (message.message == 0x201 && target >= 0) {
                keyboard_focus = false;
                pressed = target;
                return true;
            }
            if (message.message == 0x202 && pressed >= 0) {
                const bool clicked = pressed == target;
                pressed = -1;
                if (clicked)
                    tab.select(static_cast<Page>(target));
                return true;
            }
            return false;
        }
        bool keyboard(const InputMessage& m) override {
            if (m.message != 0x100 || tab.focused_widget() != this ||
                (m.parameter != 0x25 && m.parameter != 0x27))
                return false;
            const auto delta = m.parameter == 0x25 ? page_count - 1 : 1;
            tab.select(static_cast<Page>((tab.page + delta) % page_count));
            keyboard_focus = true;
            request_focus();
            return true;
        }
        void draw(RenderQueue& queue, Point origin, std::uint32_t) const override {
            const auto& b = geometry.bounds;
            const int stride = step();
            if (b.width < int(page_count))
                return;
            const int size = std::max(1, std::min({stride - 2, b.height - 4,
                round_layout_coordinate(find_menu()->scale * 38.0f)}));
            const int row_y = origin.y + b.y + (b.height - size) / 2;
            const int row_x = origin.x + b.x + row_offset(stride);
            for (std::size_t i = 0; i < page_count; ++i) {
                const int x = row_x + int(i) * stride + (stride - size) / 2;
                const int y = row_y;
                const int foreground = i == tab.page ? 247 : int(i) == hover ? 178 : 121;
                constexpr int background = 0x17;
                auto mask = icons[i];
                auto coverage = [&](int px, int py) {
                    if (px < 0 || py < 0 || px >= icon_side || py >= icon_side)
                        return 0;
                    const char ch = mask[py * icon_side + px];
                    return ch <= '9' ? ch - '0' : ch - 'a' + 10;
                };
                for (int row = 0; row < size; ++row) {
                    const float sy = (row + 0.5f) * icon_side / size - 0.5f;
                    const int y0 = sy < 0 ? -1 : int(sy);
                    const float fy = sy - y0;
                    auto shade = [&](int col) {
                        const float sx = (col + 0.5f) * icon_side / size - 0.5f;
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
                            queue.rectangle({x + first, y + row, end - first, 1,
                                             0xff000000u | (std::uint32_t(gray) * 0x010101u)});
                        first = end;
                    }
                }
                if (i == tab.page && keyboard_focus && tab.focus.identity == identity)
                    queue.rectangle({x + 6, row_y + size + 1, std::max(0, size - 12), 1, 0xffb8b8b8u});
            }
        }
    };

    Category category;
    Selector selector;
    PlayerEspMenu player;
    ColoredModelsMenu models;
    ColoredModelsMenu local_models;
    OtherEspMenu other;
    EffectsMenu effects;
    Page page = players;
    std::array<std::vector<Widget*>, 5> excluded;

    RootVisualsTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"VISUALS", next, b.identities),
          category(this, u"Category", {0, 24, 0, -1}, 1, false, b.identities),
          selector(category, *this, b.identities), player(*this, b.configuration, b.identities),
          models(*this, b.configuration, b.identities),
          local_models(*this, b.configuration, b.identities),
          other(*this, b.configuration, b.identities),
          effects(*this, b.configuration, b.identities, b.camera) {
        local_models.category().name = u"Local player model";
        // Present selected Effects controls in the world model panel while
        // retaining them in Effects for existing category config lookups.
        constexpr std::array<std::uint32_t, 10> world_effect_hashes{
            0xA8321370, 0x4CBB0E86, 0xB589F662, 0x3A5285A6, 0x635F47DE,
            0xD54A1CBD, 0x4C044F71, 0xC82CBD3B, 0xF9200DEF, 0x921CAA0A};
        for (auto hash : world_effect_hashes) {
            if (auto* widget = effects.find(hash)) {
                widget->parent = &models.category();
                models.category().elements.push_back(widget);
            }
        }
        category.fixed_height = category.default_fixed_height = 70;
        category.elements.push_back(&selector);
        categories.insert(categories.begin(), &category);
        select(players);
    }

    static bool is(std::u16string_view name, std::initializer_list<std::u16string_view> list) {
        return std::find(list.begin(), list.end(), name) != list.end();
    }
    template <class Membership>
    void filter(Category& panel, std::size_t index, Membership membership) {
        auto& list = excluded[index];
        list.clear();
        for (auto* control : panel.elements)
            if (!membership(*control))
                list.push_back(control);
        panel.unpresented = &list;
    }
    static bool model_group_visible(Page current, std::u16string_view group) {
        return (current != world && group == u"Disable model occlusion") ||
               (current == world && is(group, {u"Disable post processing", u"Disable rendering of teammates",
                   u"Disable rendering of ragdolls", u"Bullet tracers", u"Bullet impacts", u"Modulate harmless molotovs",
                   u"Ragdolls", u"Weapons", u"Shadow", u"Props"})) ||
               (current == players && group == u"Player") ||
               (current == teammates && group == u"Teammate");
    }
    struct PanelPlacement { GridPosition grid; bool visible; };
    static std::array<PanelPlacement, 5> page_placements(Page current) {
        const bool player_page = current == players || current == teammates;
        return {{
            {GridPosition{0, 12, 0, 24}, player_page},
            {current == world ? GridPosition{0, 12, 12, 12} :
             player_page ? GridPosition{12, 12, 0, 12} : GridPosition{12, 12, 0, 24},
             player_page || current == world},
            {GridPosition{12, 12, 12, 12}, current == teammates},
            {current == world ? GridPosition{0, 12, 0, 12} :
             current == players ? GridPosition{12, 12, 12, 12} : GridPosition{12, 12, 0, 24},
             current == players || current == world || current == hud},
            {current == world ? GridPosition{12, 12, 0, 24} : GridPosition{0, 12, 0, 24},
             current == world || current == hud}
        }};
    }
    static void set_placement(Category& panel, const PanelPlacement& placement) {
        panel.column = placement.grid.column;
        panel.column_span = placement.grid.column_span;
        panel.row = placement.grid.row;
        panel.row_span = placement.grid.row_span;
        panel.movable = panel.resizable = false;
        panel.visible = placement.visible;
    }
    void layout_categories() override {
        player.close_flag_settings(); // a resize/layout invalidates the popup anchor
        const auto positions = page_placements(page);
        set_placement(player.category(), positions[0]);
        set_placement(models.category(), positions[1]);
        set_placement(local_models.category(), positions[2]);
        set_placement(other.category(), positions[3]);
        set_placement(effects.category(), positions[4]);
        Tab::layout_categories();
    }
    bool keyboard(const InputMessage& message) override {
        for (auto* panel : categories)
            if (panel->visible && panel->keyboard(message))
                return true;
        return false;
    }
    void select(Page next) {
        player.close_flag_settings();
        focus_widget(nullptr);
        page = next;
        auto& p = player.category();
        auto& m = models.category();
        auto& local = local_models.category();
        auto& o = other.category();
        auto& e = effects.category();
        const auto positions = page_placements(page);
        std::array<Category*, 5> panels{&p, &m, &local, &o, &e};
        for (std::size_t i = 0; i < panels.size(); ++i) {
            panels[i]->reset_input();
            panels[i]->scroll.position = 0;
            set_placement(*panels[i], positions[i]);
        }


        // The script UI API uses category names as lookup keys. Keep the
        // original names on every page; only change placement and filtering.
        bool line_of_sight = false;
        filter(p, 0, [&](const Widget& c) {
            if (c.parent != &p) return false; // popup controls remain in the config category
            if (!c.name.empty()) line_of_sight = c.name == u"Line of sight";
            if (c.name == u"Teammates") return page == teammates;
            if (c.name == u"Activation type" || &c == player.find(0x4700A298) || line_of_sight)
                return page == players;
            return true;
        });
        // Unlabelled material widgets follow their own group. Behind-wall rows share the group.
        std::u16string_view model_group;
        filter(m, 1, [&](const Widget& c) {
            if (!c.name.empty() && !is(c.name, {u"Player behind wall", u"Teammate behind wall"}))
                model_group = c.name;
            if (c.parent != &m) return false;
            return model_group_visible(page, model_group);
        });
        std::u16string_view other_group;
        bool danger_tail = false;
        filter(o, 2, [&](const Widget& c) {
            if (!c.name.empty()) other_group = c.name;
            if (other_group == u"Danger Zone items") danger_tail = true;
            if (page == players)
                return is(other_group, {u"Shared ESP", u"Shared ESP with other team", u"Restrict shared ESP updates"});
            if (page == world)
                return is(other_group, {u"Dropped weapons", u"Grenades", u"Bomb", u"Predict grenade trajectory",
                                       u"Predict grenade trajectory (hit)", u"Grenade Trajectory", u"Grenade proximity warning", u"Grenade Radius", u"Hostages"});
            if (page == hud)
                return is(other_group, {u"Radar", u"Inaccuracy overlay", u"Recoil overlay", u"Crosshair",
                                       u"Spectators", u"Penetration reticle", u"Feature indicators",
                                       u"Upgrade tablet", u"Danger Zone items"}) || danger_tail;
            return false;
        });
        std::u16string_view local_group;
        filter(local, 4, [&](const Widget& c) {
            if (!c.name.empty()) local_group = c.name;
            return is(local_group, {u"Local player", u"Local player transparency", u"Local player fake",
                                    u"On shot", u"Hands", u"Weapon viewmodel"});
        });
        // Both presentations use the same config values; refresh dependencies
        // after switching so their material/color controls stay in sync.
        m.config_loaded();
        local.config_loaded();
        std::u16string_view effect_group;
        filter(e, 3, [&](const Widget& c) {
            if (!c.name.empty()) effect_group = c.name;
            if (c.parent != &e) return false; // these settings are shown in the world model panel
            const bool hud_effect = is(effect_group, {u"Visual recoil adjustment", u"Remove scope overlay", u"Instant scope"});
            const bool camera = is(effect_group, {u"Force third person (alive)", u"Force third person (dead)"});
            return page == hud ? hud_effect || camera : !hud_effect && !camera;
        });
        resize(menu_input->slider_metrics);
    }
};

} // namespace skeet::ui
