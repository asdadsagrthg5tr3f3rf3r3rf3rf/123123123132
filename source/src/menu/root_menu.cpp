#include "skeet/menu/root_menu.hpp"
#include "visuals_categories.hpp"
#include "enemy_esp_preview.hpp"
#include "skeet/menu/anti_aim_menu.hpp"
#include "skeet/menu/anti_aim_extra_menu.hpp"
#include "skeet/menu/legit_menu.hpp"
#include "skeet/menu/rage_menu.hpp"
#include "skeet/rage/group_storage.hpp"
#include "skeet/menu/skins_menu.hpp"
#include "skeet/menu/players_menu.hpp"
#include "skeet/menu/config_menu.hpp"
#include "skeet/misc/settings_runtime.hpp"
#include "skeet/skins/native_catalog.hpp"
#include "skeet/script/owner.hpp"
#include "skeet/render/icon_cache.hpp"
#include "skeet/render/backend_container.hpp"
#include "skeet/render/menu_window_assets.hpp"
#include "skeet/render/dpi_bridge.hpp"
#include "skeet/input/runtime.hpp"
#include "skeet/menu/category_config.hpp"
#include "skeet/config_storage/load_state.hpp"
#include "skeet/button.hpp"
#include <algorithm>
#include <cstring>
#include <optional>
#include <stdexcept>

namespace skeet::ui {

namespace {
void aa_notification(MenuWindow&, std::uint32_t);
struct AANotification {
    MenuWindow& window;
    WindowNotification node{0x16, aa_notification, nullptr};
    explicit AANotification(MenuWindow& owner) : window(owner) {
        if (window.notifications.size() < 2)
            throw std::logic_error("Main menu requires initialized window notifications");
        const auto bucket = node.key % (window.notifications.size() - 1);
        node.next = window.notifications[bucket];
        window.notifications[bucket] = &node;
    }
    ~AANotification() {
        if (window.notifications.size() < 2)
            return;
        auto** link = &window.notifications[node.key % (window.notifications.size() - 1)];
        while (*link && *link != window.notifications.back() && *link != &node)
            link = &(*link)->next;
        if (*link == &node)
            *link = node.next;
    }
};
struct RootRageTab final : Tab {
    RootMenuBindings& bindings;
    std::uint32_t selected = 0;
    RageWeaponGroupState group_state;
    RageWeaponClipboardContext clipboard;
    RageWeaponMenu weapon;
    RageAimbotMenu aimbot;
    RageOtherMenu other;
    RootRageTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"RAGE", next, b.identities),
          bindings(b), group_state{window,
                                   b.configuration.descriptors,
                                   b.rage_groups.blob_descriptors(),
                                   b.baseline_a,
                                   b.baseline_b,
                                   0},
          clipboard{group_state, &selected, &b.clipboard},
          weapon(*this, selected, b.rage_groups.enabled_descriptors(),
                 rage_weapon_clipboard_actions(clipboard), b.identities),
          aimbot(*this, b.configuration, b.identities),
          other(*this, b.configuration, b.identities) {
        weapon.selector().icons = b.icons.selector_provider();
    }
    void activate() override {
        update_rage_hit_chance_visibility(*aimbot.find(0x3f5e5553), bindings.engine,
                                          bindings.accuracy_variable);
    }
};
struct RootAntiAimTab final : Tab {
    AANotification notification;
    AntiAimMenu angles;
    FakeLagMenu fake_lag;
    AntiAimOtherMenu other;
    RootAntiAimTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"AA", next, b.identities),
          notification(window), angles(*this, b.configuration, b.identities),
          fake_lag(*this, b.configuration, b.identities),
          other(*this, b.configuration, b.identities) {}
};
void aa_notification(MenuWindow& window, std::uint32_t) { // 4334191F
    if (window.tabs.size() > static_cast<std::size_t>(RootTab::anti_aim))
        static_cast<RootAntiAimTab*>(window.tabs[static_cast<std::size_t>(RootTab::anti_aim)])
            ->fake_lag.limit_slider()
            .update_value_text();
}
struct RootLegitTab final : Tab {
    Category reserved[3];
    RootLegitTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"", next, b.identities) {
        next.y -= geometry.bounds.height;
        visible = false;
    }
};
struct RootMiscTab final : Tab {
    RootMenuBindings& bindings;
    MiscellaneousMenu miscellaneous;
    MovementMenu movement;
    SettingsMenu settings;
    RootMiscTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"MISC", next, b.identities),
          bindings(b), miscellaneous(*this, b.configuration, b.identities, b.miscellaneous,
                                     b.upgrade_tablet, b.expose_tablet),
          movement(*this, b.configuration, b.identities),
          settings(*this, b.configuration, b.identities, b.settings_values, b.settings_runtime) {}
    void activate() override { // 433F4A39
        auto* slider = settings.max_usercmd_ticks_slider();
        if (!slider || !slider->visible ||
            bindings.settings_values.maximum_usercmd_ticks ==
                bindings.globals.previous_max_usercmd_ticks)
            return;
        bindings.globals.previous_max_usercmd_ticks =
            bindings.settings_values.maximum_usercmd_ticks;
        slider->value_changed();
    }
};
struct RootSkinsTab final : Tab {
    SkinsMenu menu;
    RootSkinsTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"SKINS", next, b.identities),
          menu(*this, b.configuration, b.identities, b.skins_catalog, b.skins_refresh) {}
    void activate() override {
        menu.activate();
    }
};
struct RootPlayersTab final : Tab {
    PlayersMenu menu;
    RootPlayersTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"PLAYERS", next, b.identities),
          menu(*this, b.identities, b.player_state, b.player_bindings) {}
    void activate() override {
        menu.activate();
    }
};
struct RootConfigTab final : Tab {
    ConfigPresetsMenu presets;
    ScriptsMenu scripts;
    RootConfigTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"CONFIG", next, b.identities),
          presets(*this, b.identities, b.presets),
          scripts(*this, b.identities, b.script_values, b.scripts.modules().manager(), &window) {
        presets.refresh();
    }
    void activate() override {
        scripts.activate();
    }
};
struct RootLuaTab final : Tab {
    std::unique_ptr<Category> first, second;
    RootLuaTab(MenuWindow& window, RootMenuBindings& b, Point& next)
        : Tab(window.navigation, window.input, window.geometry, u"Lua", next, b.identities) {}
    void construct_categories(WidgetIdentities& identities) {
        first =
            std::make_unique<Category>(this, u"A", GridPosition{0, 12, 0, 24}, 0, true, identities);
        categories.push_back(first.get());
        second = std::make_unique<Category>(this, u"B", GridPosition{12, 12, 0, 24}, 0, true,
                                            identities);
        categories.push_back(second.get());
    }
};
void reset_tab(void* raw) {
    static_cast<Tab*>(raw)->reset_input();
}
void activate_tab(void* raw) {
    static_cast<Tab*>(raw)->activate();
}
}

struct RootMenu::Data {
    MenuWindow& window;
    RootMenuBindings bindings;
    script::UiBindings& script_ui;
    script::ClientBindings& script_client;
    MenuWindow* window_address;
    std::array<Button, 3> section_buttons;
    std::size_t section_tab = static_cast<std::size_t>(RootTab::count);
    Point section_origin{};
    Rectangle section_bounds{};
    EnemyEspPreview preview;
    bool preview_active() const {
        return visuals && window.navigation.active_tab == visuals->identity &&
               visuals->page == RootVisualsTab::players && bindings.enemy_esp && bindings.model_colors;
    }
    bool section_available() const {
        return section_tab < window.tabs.size();
    }
    void position_buttons() {
        const auto scale = window.input.scale;
        const int width = round_layout_coordinate(82 * scale);
        const int height = round_layout_coordinate(23 * scale);
        section_bounds = {section_origin.x, section_origin.y, width + 6, 3 * height + 6};
        for (std::size_t i = 0; i < section_buttons.size(); ++i)
            section_buttons[i].geometry.bounds = {
                section_origin.x + 3, section_origin.y + 3 + int(i) * height, width, height};
    }
    static bool input_section(void* context, WindowMessage& message) {
        auto& self = *static_cast<Data*>(context);
        const auto& input = message.input;
        if (input.message == 0x100 && input.parameter == 0x1b && self.section_available()) {
            self.section_tab = self.window.tabs.size();
            return true;
        }
        Point cursor{static_cast<std::int16_t>(input.key_data),
                     static_cast<std::int16_t>(input.key_data >> 16)};
        auto* focused = self.window.tabs.at(self.window.navigation.active_tab)->focused_widget();
        if (!self.preview_active() || (focused && focused->input_priority() >= 2))
            self.preview.reset_input();
        else if (!self.section_available() && !(self.window.input.mouse_flags & 12u) &&
                 self.preview.input(input, cursor))
            return true;
        if (input.message == 0x204 && !(self.window.input.mouse_flags & 12u)) {
            const Point local{cursor.x - self.window.position.x, cursor.y - self.window.position.y};
            self.section_tab = self.window.tabs.size();
            for (auto* tab : self.window.tabs) {
                if (!tab->visible || !tab->hit_test(local)) continue;
                self.section_tab = tab->identity;
                self.section_origin = {cursor.x, cursor.y};
                self.position_buttons();
                WindowClientBounds client{};
                const auto& services = self.window.event_services;
                if (services.client_bounds(services.context, self.window.native_window, client)) {
                    self.section_origin.x = std::clamp(cursor.x, 0, std::max(0, client.right - self.section_bounds.width));
                    self.section_origin.y = std::clamp(cursor.y, 0, std::max(0, client.bottom - self.section_bounds.height));
                    self.position_buttons();
                }
                for (auto& button : self.section_buttons) button.reset_input();
                return true;
            }
        }
        if (!self.section_available()) return false;
        if (input.message == 0x205) return true;
        if (input.message != 0x200 && input.message != 0x201 && input.message != 0x202) return false;
        if (input.message == 0x201 && !contains(self.section_bounds, cursor)) {
            self.section_tab = self.window.tabs.size();
            return false;
        }
        for (auto& button : self.section_buttons)
            if (button.mouse(input, cursor)) return true;
        return contains(self.section_bounds, cursor);
    }
    static void draw_section(void* context, RenderQueue& queue, std::uint32_t accent, bool background) {
        auto& self = *static_cast<Data*>(context);
        if (background) {
            if (!self.preview_active()) {
                if (self.bindings.enemy_esp && self.bindings.model_colors)
                    self.preview.model_3d.warm_up(self.bindings.preview_engine);
                return;
            }
            self.preview.layout(self.window, queue.screen());
            self.preview.draw(queue, accent, *self.bindings.enemy_esp,
                              self.bindings.model_colors->player, self.bindings.icons,
                              self.bindings.preview_engine, self.bindings.renderer);
            return;
        }
        if (!self.section_available()) return;
        const auto& bounds = self.section_bounds;
        const auto old_depth = queue.get_depth();
        queue.set_depth(0.10f);
        queue.outlined_rectangle({bounds.x, bounds.y, bounds.width, bounds.height, 0xff282828},
                                 0xff0c0c0c, 1);
        for (auto& button : self.section_buttons) button.draw(queue, {}, accent);
        queue.set_depth(old_depth);
    }
    void player_section_action(std::size_t action) {
        auto& menu = players->menu;
        const auto slot = menu.selected_player;
        if (!menu.player_list().enabled || slot < 1 ||
            std::size_t(slot) >= bindings.player_state.records.size()) return;
        auto& settings = bindings.player_state.records[slot].adjustments;
        constexpr ConfigRecordKey key{sizeof(players::Adjustments), 6, 0xCB3072ADu};
        ConfigBytes stream;
        if (action == 0) {
            initialize_config_stream(stream);
            append_config_record(stream, key, std::as_bytes(std::span(&settings, 1)));
            write_rage_clipboard(stream, bindings.clipboard, window.native_window);
            return;
        }
        if (action == 1) {
            read_rage_clipboard(stream, bindings.clipboard);
            const auto record = find_config_record(stream, key);
            if (!record) return;
            players::Adjustments replacement{};
            std::memcpy(&replacement, record->value.data(), sizeof replacement);
            replacement.pitch = std::clamp(replacement.pitch, -90, 90);
            replacement.body_yaw = std::clamp(replacement.body_yaw, -60, 60);
            replacement.prefer_body_aim = std::min(replacement.prefer_body_aim, 3u);
            replacement.safe_point = std::min(replacement.safe_point, 2u);
            settings = replacement;
        } else settings = {};
        menu.activate();
    }
    void section_action(std::size_t action) {
        if (!section_available()) return;
        const auto target = section_tab;
        section_tab = window.tabs.size();
        const auto active = static_cast<RootTab>(target);
        if (active == RootTab::players) {
            player_section_action(action);
            return;
        }
        if (active == RootTab::lua) {
            ConfigBytes script_values;
            if (action == 0) {
                script_values = script::save_script_ui_values(script_ui);
                write_rage_clipboard(script_values, bindings.clipboard, window.native_window);
            } else if (action == 1) {
                read_rage_clipboard(script_values, bindings.clipboard);
                script::restore_script_ui_values(script_ui, script_values, &config_loading_flag());
            } else {
                script::restore_script_ui_values(script_ui, bindings.baseline_b.bytes(),
                                                 &config_loading_flag());
            }
            return;
        }
        auto& registry = bindings.configuration.descriptors;
        auto& tab = *window.tabs[target];
        std::vector<ConfigDescriptor*> descriptors;
        auto add = [&](ConfigDescriptor* descriptor) {
            if (descriptor && std::find(descriptors.begin(), descriptors.end(), descriptor) == descriptors.end())
                descriptors.push_back(descriptor);
        };
        for (auto* category : tab.categories)
            for (auto* descriptor : collect_category_config(*category, registry)) add(descriptor);
        BooleanConfig lua_enabled{{{nullptr, nullptr, 0x49BE01A3u}, 1, ConfigType::boolean, 0},
                                  bindings.script_values.enabled};
        BooleanConfig lua_unsafe{{{nullptr, nullptr, 0x49BE01A4u}, 1, ConfigType::boolean, 0},
                                 bindings.script_values.allow_unsafe};
        if (active == RootTab::config) {
            add(&lua_enabled);
            add(&lua_unsafe);
        }
        if (active == RootTab::skins) {
            constexpr std::uint32_t hashes[] = {
                0xDE88B6DC, 0x588FC522, 0xF6D4D395, 0x82097AD3, 0x3A8EF907, 0xE5249CA0,
                0x7439E8B5, 0x5101537E, 0xE13F61E0, 0x7CFD0011, 0x7A96CF10, 0x7A96CF11,
                0x7A96CF12, 0x7A96CF13, 0x191A5A61, 0x6CAF4832, 0x3EB3F20B, 0x8191D9BC,
                0xD347BC87, 0xD4F2A320, 0xE0BDA969, 0xB3C4B6CA, 0x9AB5333C, 0xB6218FEC,
                skins::weapon_ct_config_hash};
            for (auto hash : hashes) add(static_cast<ConfigDescriptor*>(find_config(registry, hash)));
        }
        if (active == RootTab::rage) {
            for (auto* descriptor : bindings.rage_groups.enabled_descriptors()) add(descriptor);
            for (auto* descriptor : bindings.rage_groups.blob_descriptors()) add(descriptor);
        }
        ConfigBytes stream;
        if (action == 0) {
            if (active == RootTab::rage && rage->group_state.last_group < 12) {
                auto& group = rage->group_state.groups[rage->group_state.last_group]->value;
                ConfigBytes saved;
                save_category_config(window, registry, "rage", "aimbot", saved,
                                     bindings.baseline_a.bytes(), bindings.baseline_b.bytes());
                group = saved;
            }
            initialize_config_stream(stream);
            for (auto* descriptor : descriptors)
                if (!serialize_config_value(*descriptor, stream)) return;
            write_rage_clipboard(stream, bindings.clipboard, window.native_window);
            return;
        }
        if (action == 1) {
            read_rage_clipboard(stream, bindings.clipboard);
            std::erase_if(descriptors, [&](const auto* descriptor) {
                return !find_config_record(stream, config_record_key(*descriptor));
            });
            if (descriptors.empty()) return;
            load_category_config_values(descriptors, stream);
        } else {
            load_category_config_values(descriptors, {}, bindings.baseline_a.bytes());
        }
        if (active == RootTab::rage) {
            rage->group_state.last_group = UINT32_MAX;
            switch_rage_weapon_group(rage->group_state, &rage->selected);
        }
        if (active == RootTab::config) {
            bindings.script_values.enabled = action == 2 ? 0 : lua_enabled.value != 0;
            bindings.script_values.allow_unsafe = action == 2 ? 0 : lua_unsafe.value != 0;
        }
        tab.config_loaded();
        tab.activate();
    }
    template <std::size_t Action>
    static void use_section(void* context, Widget&) { static_cast<Data*>(context)->section_action(Action); }
    PlayersMenu* player_menu_address = nullptr;
    MainMenuAssets assets;
    std::optional<RendererDpiBridge> renderer_dpi;
    std::array<MenuTab, 9> navigation{};
    RootRageTab* rage = nullptr;
    RootAntiAimTab* anti_aim = nullptr;
    RootLegitTab* legit = nullptr;
    RootVisualsTab* visuals = nullptr;
    RootMiscTab* misc = nullptr;
    RootSkinsTab* skins = nullptr;
    RootPlayersTab* players = nullptr;
    RootConfigTab* config = nullptr;
    RootLuaTab* lua = nullptr;
    Data(MenuWindow& w, RootMenuBindings b)
        : window(w), bindings(b), script_ui(b.scripts.modules().ui_bindings()),
          script_client(b.scripts.modules().client().bindings), window_address(&w) {
        constexpr std::array<std::u16string_view, 3> labels{u"Copy", u"Paste", u"Reset"};
        constexpr std::array callbacks{use_section<0>, use_section<1>, use_section<2>};
        for (std::size_t i = 0; i < labels.size(); ++i) {
            section_buttons[i].name = labels[i];
            section_buttons[i].callbacks.push_back({this, callbacks[i]});
        }
    }
    template <class Type> Type* add(Point& next) {
        auto tab = std::make_unique<Type>(window, bindings, next);
        auto* result = tab.get();
        append_menu_tab(window, std::move(tab));
        return result;
    }
    RootMenuLayoutTargets targets() const {
        auto& legit_categories = legit->reserved;
        return {{{&rage->aimbot.category(), &rage->other.category(), &anti_aim->angles.category(),
                  &anti_aim->other.category(), &anti_aim->fake_lag.category(), &legit_categories[0],
                  &legit_categories[1], &legit_categories[2], &visuals->player.category(),
                  &visuals->models.category(), &visuals->other.category(),
                  &visuals->effects.category(), &misc->miscellaneous.category(),
                  &misc->movement.category(), &misc->settings.category(),
                  &config->presets.category(), &config->scripts.category()}},
                {{&players->menu.players_category(), &players->menu.adjustments_category()}}};
    }
};
RootMenu::RootMenu(MenuWindow& window, RootMenuBindings bindings)
    : data_(std::make_unique<Data>(window, bindings)) {
    auto& modules = bindings.scripts.modules();
    if (!bindings.baseline_a.same_source(bindings.presets.baseline_view()) ||
        !bindings.baseline_b.is_script_state(modules.shutdown_state()))
        throw std::invalid_argument(
            "Main menu requires the preset baseline and its script owner's live configuration");
    modules.validate_menu(window, bindings.configuration, bindings.identities,
                          bindings.player_state, bindings.input);
    modules.validate_renderer_binding(bindings.renderer, bindings.dpi);
    modules.bind_script_settings(bindings.script_values);
    if (!window.tabs.empty())
        throw std::invalid_argument("Main menu composition requires its initialized empty window");
    if (bindings.input.main_menu != &window)
        throw std::invalid_argument("Main menu composition requires the canonical input window");
    if ((bindings.input.hotkey_registry &&
         bindings.input.hotkey_registry != &bindings.configuration.hotkeys) ||
        (bindings.input.menu_hotkey &&
         bindings.input.menu_hotkey != &bindings.settings_values.menu_key))
        throw std::invalid_argument("Main menu and input must use the same registered menu hotkey");
    if (static_cast<const void*>(&bindings.settings_values.lock_layout) !=
        static_cast<const void*>(&window.event_state->window_size_locked))
        throw std::invalid_argument("Main menu layout lock must use the native window-state byte");
    if (&bindings.settings_values.dpi_scale != &bindings.dpi.selection)
        throw std::invalid_argument("Main menu DPI must use the shared settings value");
    bindings.input.bind_configuration(bindings.configuration, bindings.settings_values.menu_key);
    auto& d = *data_;
    d.renderer_dpi.emplace(bindings.dpi, bindings.renderer);
    bindings.settings_runtime.gui_dpi = &bindings.dpi;
    bindings.settings_runtime.main_menu = &window;
    bindings.settings_runtime.engine = bindings.engine;
    window.tabs.reserve(9);
    Point next{6, 20};
    d.rage = d.add<RootRageTab>(next);
    d.anti_aim = d.add<RootAntiAimTab>(next);
    bindings.settings_runtime.fakelag_limit = &d.anti_aim->fake_lag.limit_slider();
    d.legit = d.add<RootLegitTab>(next);
    d.visuals = d.add<RootVisualsTab>(next);
    d.misc = d.add<RootMiscTab>(next);
    d.skins = d.add<RootSkinsTab>(next);
    d.players = d.add<RootPlayersTab>(next);
    d.player_menu_address = &d.players->menu;
    d.config = d.add<RootConfigTab>(next);
    d.lua = d.add<RootLuaTab>(next);
    d.lua->construct_categories(bindings.identities);
    d.lua->set_visible(false);
    bindings.skins_catalog.initialize(d.skins->menu);
    d.lua->resize(window.input.slider_metrics);
    const auto targets = d.targets();
    constexpr std::array<std::size_t, 15> reset_indices{2,  3,  4,  5,  6,  7,  8, 9,
                                                        10, 11, 12, 13, 14, 15, 16};
    for (std::size_t i = 0; i < reset_indices.size(); ++i)
        bindings.settings_runtime.reset_targets.categories[i] =
            targets.categories[reset_indices[i]];
    bindings.settings_runtime.reset_targets.additional_categories = targets.players;
    for (std::size_t i = 0; i < d.navigation.size(); ++i)
        d.navigation[i] = {window.tabs[i], reset_tab, activate_tab};
    window.navigation.tabs = d.navigation;
    modules.bind_menu(window, bindings.configuration, bindings.identities, bindings.player_state,
                      bindings.input, d.players->menu);
    window.section_actions = &d;
    window.section_input = Data::input_section;
    window.section_draw = Data::draw_section;
}
RootMenu::~RootMenu() {
    auto& d = *data_;
    d.preview.shutdown(&d.bindings.renderer);
    d.window.section_actions = nullptr;
    d.window.section_input = nullptr;
    d.window.section_draw = nullptr;
    if (d.bindings.input.main_menu == d.window_address &&
        d.window.navigation.tabs.data() == d.navigation.data())
        d.window.navigation.tabs = {};
    if (d.script_ui.window == d.window_address)
        d.script_ui.window = nullptr;
    if (d.script_client.players_menu == d.player_menu_address)
        d.script_client.players_menu = nullptr;
}
Tab& RootMenu::tab(RootTab index) const {
    return *data_->window.tabs.at(static_cast<std::size_t>(index));
}
const std::uintptr_t& RootMenu::native_window() const noexcept {
    return data_->window.native_window;
}
MenuWindow& RootMenu::window() const noexcept {
    return data_->window;
}
RageWeaponMenu& RootMenu::rage_weapon_menu() const {
    return data_->rage->weapon;
}
RageWeaponGroupState& RootMenu::rage_group_state() const {
    return data_->rage->group_state;
}
std::uint32_t& RootMenu::selected_rage_group() const {
    return data_->rage->selected;
}
SkinsMenu& RootMenu::skins_menu() const {
    return data_->skins->menu;
}
PlayersMenu& RootMenu::players_menu() const {
    return data_->players->menu;
}
ConfigPresetsMenu& RootMenu::presets_menu() const {
    return data_->config->presets;
}
ConfigPresetsManager& RootMenu::preset_manager() const noexcept {
    return data_->bindings.presets;
}
ScriptsMenu& RootMenu::scripts_menu() const {
    return data_->config->scripts;
}
script::ScriptModulesOwner& RootMenu::script_modules() const noexcept {
    return data_->bindings.scripts.modules();
}
script::ScriptOwner& RootMenu::script_owner() const noexcept {
    return data_->bindings.scripts;
}
void RootMenu::initialize_renderer_resources(RendererContainer& renderer) {
    initialize_main_menu_assets(data_->window, renderer.backend(), data_->assets);
}
std::uint32_t RootMenu::tab_atlas_texture() const noexcept {
    return data_->assets.tab_atlas;
}
RootMenuLayoutTargets RootMenu::layout_targets() const {
    return data_->targets();
}
void RootMenu::capture_layout(std::array<std::int32_t, 21>& destination) {
    auto& runtime = data_->bindings.settings_runtime;
    capture_menu_layout(data_->targets(), destination, &destination == &runtime.default_layout,
                        runtime.reset_targets.additional_defaults);
}
}
