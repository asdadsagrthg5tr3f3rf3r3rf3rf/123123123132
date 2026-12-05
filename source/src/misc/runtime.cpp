#include "skeet/misc/runtime.hpp"
#include "skeet/engine/interface_call.hpp"
#include <cstdio>
#include <cstring>
#include <windows.h>

namespace skeet::misc {
using engine::invoke;
namespace {
template <class T> T read(const void* object, std::uint32_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof(value));
    return value;
}
template <class T> void write(void* object, std::uint32_t offset, T value) {
    std::memcpy(static_cast<std::byte*>(object) + offset, &value, sizeof(value));
}
const char* command_line_import() {
    return GetCommandLineA();
}
int format_name_import(char* destination, std::size_t capacity, const char* name) {
    return sprintf_s(destination, capacity, "name %s", name);
}
int suffix_import(char* destination, int capacity) {
    return WideCharToMultiByte(CP_UTF8, 0, L"~\u3164~\u3164", -1, destination, capacity, nullptr,
                               nullptr);
}
}

RuntimeImports::RuntimeImports()
    : command_line(command_line_import), format_name_command(format_name_import),
      append_name_suffix(suffix_import) {}
Runtime::Runtime(RuntimeInterfaces& interfaces, AutoAcceptPatchState& patch,
                 client::ChannelHookState& channel_state, RuntimeOffsets offsets)
    : interfaces(interfaces), offsets(offsets), auto_accept_patch(patch), channel(channel_state) {
    error_log.cvar = interfaces.cvar;
    error_log.disabled = interfaces.drawing_suspended;
    error_log.hud_slot = interfaces.log_hud_slot;
    clan_tag.engine = interfaces.engine;
    clan_tag.game_rules = interfaces.game_rules;
    clan_tag.game_phase_offset = offsets.game_phase;
    ping_spike.engine = interfaces.engine;
}

void Runtime::auto_accept_changed() {
    auto& patch = auto_accept_patch.metadata;
    if (!patch.replacement_table || !patch.target)
        return;
    InterlockedExchangePointer(static_cast<void* volatile*>(patch.target),
                               *auto_accept_enabled ? patch.replacement_table
                                                    : patch.original_table);
}

void Runtime::ping_spike_changed(bool enabled) {
    if (!enabled)
        return;
    client::restore_channel_hook(interfaces.engine, channel); //complete shared433CBDFD
}
void Runtime::restore_ping_channel() {
    if (!channel.replacement_table)
        return;
    auto* active = invoke<void*>(interfaces.engine, 78);
    if (!active || *static_cast<void***>(active) != channel.replacement_table)
        return;
    InterlockedExchangePointer(static_cast<void* volatile*>(active), channel.expected_table);
}

void Runtime::upgrade_tablet_changed() {
    const auto* command_line = imports.command_line();
    if (!command_line || !std::strstr(command_line, "-insecure"))
        return;
    if (!*upgrade_tablet_enabled) {
        for (const auto& entry : tablet_flags) {
            auto* parent = read<void*>(entry.variable, 0x1C);
            write(parent, 0x14, entry.flags);
            parent = read<void*>(entry.variable, 0x1C);
            write(parent, 8, entry.flags);
        }
        tablet_flags.clear();
        return;
    }
    if (!tablet_flags.empty())
        return;
    auto* iterator = invoke<void*>(interfaces.cvar, 45);
    invoke<void>(iterator, 0);
    while (invoke<bool>(iterator, 2)) {
        auto* variable = invoke<void*>(iterator, 3);
        if (!invoke<bool>(variable, 1) && (invoke<std::uint32_t>(variable, 5) & 0x4012)) {
            const auto original = invoke<std::uint32_t>(variable, 5);
            tablet_flags.push_back({variable, original});
            auto* parent = read<void*>(variable, 0x1C);
            const auto mask = ~std::uint32_t(0x4012);
            write(parent, 0x14, read<std::uint32_t>(parent, 0x14) & mask);
            parent = read<void*>(variable, 0x1C);
            write(parent, 8, read<std::uint32_t>(parent, 8) & mask);
        }
        invoke<void>(iterator, 1);
    }
    invoke<void>(interfaces.allocator, 5, iterator);
}

} // namespace skeet::misc
