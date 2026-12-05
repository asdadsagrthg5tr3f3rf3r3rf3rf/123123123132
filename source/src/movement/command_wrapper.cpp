#include "skeet/movement/command_wrapper.hpp"
#include "skeet/movement/command_bindings.hpp"
#include <cmath>
#include <cstring>

namespace skeet {
namespace {
template <class T> T field(const void* object, std::uint32_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}

float horizontal_speed_squared(MovementVector velocity) {
    return velocity.x * velocity.x + velocity.y * velocity.y;
}

bool predicts_edge_drop(const MovementCommandPhaseOwner& owner, void* player,
                        const UserCommand& movement, MovementAngles angles,
                        bool previously_grounded) {
    const auto& config = owner.state.config;
    const auto& phase = owner.bindings;
    const auto& live = phase.command;
    if (!config.edge_stop.value || !hotkey_active(config.edge_stop_key.value.binding, live.input) ||
        !previously_grounded || movement_command_player_type(player, live) != 2 ||
        (movement.buttons & jump_button) ||
        (config.jump_at_edge.value && hotkey_active(phase.jump_at_edge_key, live.input)))
        return false;

    const auto flags = movement_command_player_flags(player, live);
    if (!(flags & on_ground))
        return false;

    const auto velocity = movement_command_velocity(player, live);
    MovementSimulation predicted{};
    initialize_live_movement_simulation(
        predicted, player, field<MovementVector>(player, live.fields.origin_a9ee6062), velocity,
        flags, field<std::uint32_t>(player, live.fields.simulation_mode_3d10b94c), live.simulation);
    const auto tick = [&](const UserCommand& movement, MovementAngles movement_angles) {
        simulate_live_movement_tick(predicted, live.collision, live.environment, player, movement,
                                    movement_angles);
        return (predicted.player_flags & on_ground) != 0;
    };

    bool on_surface = true;
    for (int i = 0; i < 5 && on_surface; ++i)
        on_surface = tick(movement, angles);

    for (int i = 0; i < 16 && on_surface; ++i) {
        const float speed_before = horizontal_speed_squared(predicted.velocity);
        if (!std::isfinite(speed_before) || speed_before < 0.01f)
            break;
        auto brake = movement;
        auto brake_angles = static_cast<MovementAngles>(angles);
        const bool counter = write_live_movement_counter(player, brake, predicted.velocity,
                                                         MovementAngleView{brake_angles}, live);
        on_surface = tick(brake, brake_angles);
        if (!counter || horizontal_speed_squared(predicted.velocity) >= speed_before)
            break;
    }
    return !on_surface;
}
}

bool movement_needs_edge_brake(const MovementCommandPhaseOwner& owner, void* player,
                               const client::Command& command) {
    const auto& angles = command.angles;
    return predicts_edge_drop(owner, player, command.movement, {angles[0], angles[1], angles[2]},
                              owner.state.feedback.was_grounded != 0);
}

void movement_owner_phase1(MovementCommandPhaseOwner& owner, client::Command& command) {
    process_movement_phase_one(owner.state, command, owner.bindings.command.infinite_duck != 0);
}

void movement_owner_phase2(MovementCommandPhaseOwner& owner, void* player, void* weapon,
                           client::Command& command, std::array<float, 3>& angles,
                           std::uint8_t& send_packet) {
    auto& state = owner.state;
    const auto& bindings = owner.bindings;
    const auto& live = bindings.command;
    const auto* const count = bindings.choked_commands;
    state.callback_flags_1dc &= ~1u;
    if (*count == 0) {
        // The guard reads this field even though both valid-player branches
        // join at the same origin copy. Its other branch is invalid code.
        [[maybe_unused]] volatile auto movement_flags =
            field<std::uint32_t>(player, bindings.movement_flags_38ca5228);
        state.previous_packet_origin = field<MovementVector>(player, live.fields.origin_a9ee6062);
    }
    const bool previously_grounded = state.feedback.was_grounded != 0;
    state.duck_peek.choked = *count;
    process_movement_command(state, player, weapon, command, angles, send_packet, state.feedback,
                             live);
    const MovementAngleView view(angles);
    if (predicts_edge_drop(owner, player, command.movement, view, previously_grounded) &&
        write_live_movement_counter(player, command.movement,
                                    movement_command_velocity(player, live), view, live))
        live.scheduler_flags |= 1u;
    state.feedback.was_grounded =
        static_cast<std::uint8_t>(movement_command_player_flags(player, live) & 1u);
    update_quick_peek_shot_counter(state.quick_peek,
                                   field<std::int32_t>(player, live.fields.shot_counter_8cfc633a));
}

void movement_owner_phase4(MovementCommandPhaseOwner& owner, client::CommandFrame& frame,
                           client::Command& command) {
    MovementFrame projected{frame.flags, frame.player_flags_f8};
    const MovementSettings settings{owner.state.config.jump_at_edge.value != 0,
                                    owner.state.callback_flags_1dc};
    post_prediction(settings, projected, command.movement, owner.bindings.jump_at_edge_key,
                    owner.bindings.command.input);
    frame.flags = projected.packed_flags;
}

} //namespace skeet
