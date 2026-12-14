#include "skeet/lagcomp/update_capture.hpp"
#include "skeet/lagcomp/receive_timing.hpp"
#include <cstring>
#include <cmath>
#include <limits>

namespace skeet::lagcomp {
namespace {
template <class T> T read(const void* object, std::size_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof(value));
    return value;
}
template <class T> void write(void* object, std::size_t offset, const T& value) noexcept {
    std::memcpy(static_cast<std::byte*>(object) + offset, &value, sizeof(value));
}
}
void capture_history_display_metadata(client::PlayerState& owner, void* player,
                                      const EntityStateRuntime& runtime,
                                      const HistoryPreludeOffsets& offsets, const std::int32_t* receive_tick) {
    owner.geometry.last_live_tick = receive_tick ? *receive_tick : sample_receive_tick(runtime.engine, runtime.receive_interval);
    if (read<std::uint8_t>(player, offsets.life_state_9d920e35))
        return;
    const auto handle = read<std::uint32_t>(player, runtime.offsets.weapon_handle);
    if (handle == UINT32_MAX)
        return;
    if (auto* weapon = engine::invoke<void*>(runtime.entity_list, 4, handle))
        owner.cached_definition = read<std::uint16_t>(weapon, offsets.weapon_definition_5c9f0fbb);
}
void cache_history_entity_fields(client::PlayerState& owner, void* player,
                                 const EntityStateRuntime& runtime) {
    write(&owner.native, 0x13C, read<Vector>(player, runtime.offsets.origin));
    auto* collideable = engine::invoke<void*>(player, 3);
    owner.cached_target_height = (*engine::invoke<const Vector*>(collideable, 2))[2];
    write(&owner.native, 0x134, read<float>(player, runtime.offsets.duck_amount));
    write(&owner.native, 0x138, read<std::uint32_t>(player, runtime.offsets.field_fb7e3404));
}
CachedHistoryFrame prepare_cached_history_frame(client::PlayerState& owner, LagRecordPool& pool,
                                                void* player, bool is_local,
                                                const EntityStateRuntime& runtime,
                                                const HistoryPreludeOffsets& offsets, const std::int32_t* receive_tick,
                                                const HistoryResetContext& context) {
    cache_history_entity_fields(owner, player, runtime);
    const bool dead = read<std::uint8_t>(player, offsets.life_state_9d920e35) != 0;
    if (dead || read<std::uint8_t>(player, offsets.suppressed_cde290d2)) {
        const auto reason = dead ? "life_state" : "suppressed";
        owner.reset_history(pool, reason, context);
        return {.rejection = reason};
    }
    const auto previous_time = read<float>(player, offsets.previous_time_1599541f);
    auto simulation = read<float>(player, runtime.offsets.simulation_time);
    auto ticks = calculate_simulation_tick_span(previous_time, simulation, runtime.interval);
    if (!ticks) return {.rejection = "invalid_simulation_span"};
    if (!std::isfinite(runtime.receive_interval) || runtime.receive_interval <= 0.0f)
        return {.rejection = "invalid_receive_interval"};
    const auto receive = receive_tick ? *receive_tick : sample_receive_tick(runtime.engine, runtime.receive_interval);
    if (receive == std::numeric_limits<std::int32_t>::min())
        return {.rejection = "invalid_receive_tick"};
    if (!is_local) {
        const SameTickHistoryState saved{
            read<std::int32_t>(&owner.native, 0x1E4), read<std::int32_t>(&owner.native, 0x1E0),
            read<std::int32_t>(&owner.native, 0x1DC), read<Vector>(&owner.native, 0x1C8)};
        float history = read<float>(&owner.native, 0x110);
        auto velocity = read<Vector>(player, runtime.offsets.velocity);
        const auto writes = restore_same_tick_history_fields(saved, receive, runtime.interval,
                                                             history, simulation, velocity);
        if (writes.simulation) {
            ticks = calculate_simulation_tick_span(previous_time, simulation, runtime.interval);
            if (!ticks)
                return {.rejection = "invalid_restored_span"};
            write(&owner.native, 0x110, history);
            write(player, runtime.offsets.simulation_time, simulation);
        }
        if (writes.velocity)
            write(player, runtime.offsets.velocity, velocity);
        capture_history_display_metadata(owner, player, runtime, offsets, &receive);
    }
    auto* animation = read<void*>(player, runtime.offsets.animation_state);
    const float fraction = animation ? read<float>(animation, 0x11C) : 1.0f;
    return {true, receive, animation, fraction, *ticks, nullptr};
}
} // namespace skeet::lagcomp
