#include "skeet/lagcomp/history_runtime.hpp"
#include "skeet/misc/render_diag.hpp"
#include "skeet/lagcomp/defensive_timing.hpp"
#include "skeet/lagcomp/extrapolated_record.hpp"
#include "skeet/lagcomp/packet_capture.hpp"
#include "skeet/lagcomp/packet_direction.hpp"
#include "skeet/lagcomp/resolver_detection.hpp"
#include "skeet/lagcomp/receive_timing.hpp"
#include "skeet/lagcomp/history_profile.hpp"
#include "skeet/anti_aim/body_yaw.hpp"
#include "skeet/animation/remote_update_policy.hpp"
#include "skeet/resolver_runtime/build_validation.hpp"
#include "skeet/menu/misc_menu.hpp"
#include "skeet/script/stack_diagnostics.hpp"
#include <cstdio>
#include <bit>
#include <algorithm>
#include <cmath>
#include <limits>
#include <cstring>
#include <xmmintrin.h>

namespace skeet::lagcomp {
namespace {
PlayerHistoryRecordingRuntime* installed_runtime;
template <class T> T read(const void* object, std::size_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}
template <class T> void write(void* object, std::size_t offset, const T& value) noexcept {
    std::memcpy(static_cast<std::byte*>(object) + offset, &value, sizeof value);
}
std::int32_t subtract(std::int32_t a, std::int32_t b) noexcept {
    return std::bit_cast<std::int32_t>(std::uint32_t(a) - std::uint32_t(b));
}
std::uint32_t convar_integer(const void* object) noexcept {
    for (;;) {
        const auto* parent = read<const void*>(object, 0x1C);
        if (parent == object)
            break;
        object = parent;
    }
    return read<std::uint32_t>(object, 0x30) ^
           std::uint32_t(reinterpret_cast<std::uintptr_t>(object));
}
void clear_packets(client::PlayerState& owner) noexcept {
    write(&owner.native, 0x234, std::uint32_t(0));
    owner.native.field_238 = 0;
}
void set_absolute_origin(void* player, const Vector& value, const EntityStateRuntime& entity) {
    if (!entity.set_absolute_origin)
        return;
    const auto offset = entity.offsets.transform_guard_49d93e62 - 0x14u;
    const auto saved = read<std::uint32_t>(player, offset);
    write(player, offset, UINT32_MAX);
    entity.set_absolute_origin(player, value);
    write(player, offset, saved);
}
float maximum_yaw(const void* state) noexcept {
    if (!state)
        return 58.0f;
    const anti_aim::AnimationYawInput input{read<float>(state, 0xA4),  read<float>(state, 0xF8),
                                            read<float>(state, 0xFC),  read<float>(state, 0x11C),
                                            read<float>(state, 0x334), read<float>(state, 0x338)};
    float minimum, maximum;
    anti_aim::animation_yaw_limits(input, minimum, maximum);
    return maximum;
}
struct LastLayerRestore {
    std::byte* target = nullptr;
    std::uint32_t saved;
    LastLayerRestore(void* player, const EntityNetvars& offsets) {
        const auto* descriptor = static_cast<const std::byte*>(player) + offsets.animation_layers;
        auto* layers = read<std::byte*>(descriptor, 0);
        if (layers && read<std::int32_t>(descriptor, 0xC) > 12) {
            target = layers + 0x2C0;
            saved = read<std::uint32_t>(target, 0);
            write(target, 0, std::uint32_t(0));
        }
    }
    ~LastLayerRestore() {
        if (target)
            write(target, 0, saved);
    }
};
void publish_live_fallback(client::PlayerState& owner, bool captured, std::int32_t receive_tick,
                           float interval, std::int32_t maximum_unlag_ms) {
    if (!owner.history.count ||
        owner.fallback.header.receive_tick <= owner.history.at(0).header.receive_tick)
        return;
    auto& newest = owner.history.at(0);
    if (!captured) {
        const float seconds =
            float(receive_tick) * interval - float(maximum_unlag_ms) * 0.001f;
        const auto truncated = _mm_cvtt_ss2si(_mm_set_ss(seconds));
        if (float(truncated) > float(newest.header.simulation_tick) * interval) {
            std::memcpy(&newest, &owner.fallback, sizeof(LagRecord));
            owner.fallback.header.receive_tick = -1;
            return;
        }
    }
    owner.native.flags |= 0x100u;
}
}
void bind_history_recording_runtime(PlayerHistoryRecordingRuntime& runtime) noexcept {
    installed_runtime = &runtime;
}
#if defined(_M_IX86) || defined(__i386__)
void __fastcall execute_history_record_job(void* item) {
#else
void execute_history_record_job(void* item) {
#endif
    installed_runtime->execute_job(*static_cast<HistoryJobItem*>(item));
}
void PlayerHistoryRecordingRuntime::execute_job(const HistoryJobItem& item) {
    for (std::size_t i = 0; i < pending_count_; ++i) {
        auto& pending = pending_[i];
        if (std::uintptr_t(&pending.result.record) != std::uintptr_t(item.record))
            continue;
        auto& owner = *pending.owner;
        if (std::uintptr_t(pending.player) != std::uintptr_t(item.player) ||
            !owner.history_continuity.active ||
            owner.history_continuity.generation != pending.result.generation) {
            pending.result.finish(false);
            return;
        }
        try {
            build_record(owner, pending.player, item.speed_fraction, pending.result.record, true);
            pending.result.finish(true);
        } catch (...) {
            // Do not unwind out of the pool callback and strand its completion counter.
            pending.result.finish(false);
        }
        return;
    }
}
bool PlayerHistoryRecordingRuntime::hypotheses_enabled(void* player) const {
    const auto& b = bindings_;
    if (!*b.configuration.recording_enabled)
        return false;
    if (convar_integer(b.hypotheses.game_type) == 6u) {
        const auto handle = std::uint32_t(b.hypotheses.selected_handle);
        if (handle == UINT32_MAX ||
            engine::invoke<void*>(b.entity.entity_list, 4, handle) != player)
            return false;
    }
    if (*b.configuration.resolver_enabled)
        return true;
    const auto index = engine::invoke<std::uint32_t>(static_cast<std::byte*>(player) + 8, 10);
    const auto safe_point = read<std::uint32_t>(b.globals.adjustments.settings_base(),
                                                std::size_t(index) * 0x20 + 0x14);
    if (safe_point)
        return safe_point == 2u;
    if (hotkey_active(b.hypotheses.hotkey, b.hypotheses.keys))
        return true;
    if (std::uint32_t(*b.configuration.target_hitboxes) & b.hypotheses.active_mode_mask)
        return true;
    return b.hypotheses.physical_override && (b.hypotheses.input_flags & 8u);
}
void PlayerHistoryRecordingRuntime::build_live_hypotheses(void* player, client::PlayerState& owner,
                                                    float fraction, LagRecord& record) {
    const auto& b = bindings_;
    auto input = capture_record_hypothesis_input(player, owner, record, b.entity);
    if (!input)
        return;
    input->speed_fraction = fraction;
    resolver_runtime::build_pose_candidate_matrices(record, *input, player, b.bones, b.configuration.reworked());
}
void PlayerHistoryRecordingRuntime::build_record(client::PlayerState& owner, void* player,
                                           const float& fraction, LagRecord& record,
                                           bool deferred) {
    const auto& b = bindings_;
    HistoryProfileScope profile(HistoryStage::matrices);
    struct DeferredFlags {
        void* player;
        std::ptrdiff_t offset;
        std::uint32_t saved;
        bool active;
        ~DeferredFlags() { if (active) write(player, offset, saved); }
    } restore{player, b.bones.fields.entity_flags_83a6cf2b,
              deferred ? read<std::uint32_t>(player, b.bones.fields.entity_flags_83a6cf2b) : 0, deferred};
    if (deferred) {
        const auto offset = b.bones.fields.entity_flags_83a6cf2b;
        write(player, offset, read<std::uint32_t>(player, offset) | 8u);
        write(player, b.bones.fields.ik_mask_01d0bacc, UINT32_MAX);
    } else
        engine::invoke<const Vector*>(player, 11);
    record.header.flags &= ~(4u | 0x80u);
    const auto count = b.bones.build_resolver_hitbox_matrices(player, record.header.animation_yaw,
                                                              record.matrices);
    const bool matrices_ready = resolver_runtime::complete_hitbox_matrices(count, record.matrices);
    if (!owner.resolver_activity.bypass() && hypotheses_enabled(player))
        build_live_hypotheses(player, owner, fraction, record);
    if (record.header.flags & 0x80u)
        for (const auto& alternative : record.alternatives)
            if (!resolver_runtime::complete_hitbox_matrices(19, alternative.matrices)) {
                record.header.flags &= ~0x80u;
                break;
            }
    if (matrices_ready)
        record.header.flags |= 4u; // Final write, after alternative matrices too.
}
void PlayerHistoryRecordingRuntime::publish_record(client::PlayerState& owner, void* player,
                                             const CachedHistoryFrame& frame, bool active,
                                             bool enemy, bool changed, std::uint32_t flags,
                                              float fraction, HistoryJobQueue& queue,
                                              const EntityStateRuntime& entity, std::int32_t maximum_unlag_ms,
                                              bool corrected_pose_installed) {
    const auto& b = bindings_;
    if (!active || !enemy) {
        prepare_history_capture(
            HistoryRecordingView{owner.history, owner.fallback, owner.native.flags, owner.native.resolver_index},
            b.records, active, !enemy, frame.ticks.last, changed);
        owner.publish_history();
        return;
    }
    if (const auto* newest = owner.history.find(0)) {
        if (frame.ticks.last < newest->header.simulation_tick ||
            (frame.ticks.last == newest->header.simulation_tick && !changed))
            return;
    }
    if (pending_count_ == pending_.size())
        return;
    auto& pending = pending_[pending_count_++];
    pending.owner = &owner;
    pending.player = player;
    pending.refresh_fallback = changed;
    pending.maximum_unlag_ms = maximum_unlag_ms;
    pending.interval = entity.interval;
    pending.result.begin(owner.history_continuity.generation);
    auto* record = &pending.result.record;
    LastLayerRestore layer(player, b.entity.offsets);
    {
        HistoryProfileScope profile(HistoryStage::capture);
        entity.capture_record(*record, player, b.players, &frame.receive_tick);
        record->header.simulation_tick = frame.ticks.last;
        if (owner.resolver_activity.bypass()) {
            record->header.resolver_index = record->header.resolver_mode = 0;
            record->header.resolver_state = 0;
        }
        const auto* newest = owner.history.find(0);
        const auto* previous = newest && frame.ticks.last <= newest->header.simulation_tick ?
            owner.history.find(1) : newest;
        publish_record_flags(*record, previous, *b.configuration.recording_enabled, flags,
                              b.globals.shot_angles_active);
    }
    // These builders mutate live poses, flags and shared engine timing. Staging
    // only isolates their OUTPUT, not those inputs. Keep capture/build on the
    // recording thread until the engine-facing builders are fully detached.
    pending.corrected_pose = corrected_pose_installed;
    (void)queue;
    {
        try {
            build_record(owner, player, fraction, *record, false);
            pending.result.finish(true);
        } catch (...) {
            pending.result.finish(false);
        }
    }
}
void PlayerHistoryRecordingRuntime::commit_pending() {
    for (std::size_t i = 0; i < pending_count_; ++i) {
        auto& pending = pending_[i];
        auto& owner = *pending.owner;
        if (!pending.result.ready_for(owner.history_continuity.generation, owner.history_continuity.active))
            continue;
        const auto& record = pending.result.record;
        const auto slot = commit_history_build_result(
            pending.result, owner.history_continuity.generation, owner.history_continuity.active,
            HistoryRecordingView{owner.history, owner.fallback, owner.native.flags, owner.native.resolver_index},
            bindings_.records, pending.refresh_fallback);
        if (!slot.record)
            continue;
        if (slot.kind == HistoryCaptureKind::inserted)
            owner.recorded_poses[owner.history.first] = {pending.result.generation,
                record.header.simulation_tick, record.header.receive_tick, pending.corrected_pose, true};
        if (owner.resolver_activity.active())
            owner.attempt_confidence.observe(owner.history_continuity.generation,
                record.header.simulation_tick,
                resolver_runtime::AttemptConfidence::motion_class(
                    record.header.velocity[0], record.header.velocity[1], record.header.player_flags),
                pending.interval);
        publish_live_fallback(owner, slot.kind == HistoryCaptureKind::fallback,
                             record.header.receive_tick, pending.interval, pending.maximum_unlag_ms);
        owner.publish_history();
    }
    pending_count_ = 0;
}
void PlayerHistoryRecordingRuntime::record_players(void* local) {
    // Native4340C971 allocates both direction regions on this invocation's
    // stack, reusing them across its player loop, never as process state.
    HistoryRecordingScratch scratch;
    record_players(local, scratch);
}
void PlayerHistoryRecordingRuntime::record_players(void* local, HistoryRecordingScratch& scratch) {
    if (recording_.test_and_set(std::memory_order_acquire))
        return;
    struct RecordingGuard {
        std::atomic_flag& flag;
        std::uint64_t start_qpc;
        ~RecordingGuard() {
            auto& diag = misc::render_diag();
            diag.history_calls.fetch_add(1, std::memory_order_relaxed);
            diag.history_qpc.fetch_add(misc::RenderDiag::now_qpc() - start_qpc,
                                       std::memory_order_relaxed);
            flag.clear(std::memory_order_release);
        }
    } guard{recording_, misc::RenderDiag::now_qpc()};
    pending_count_ = 0;
    const auto& b = bindings_;
    // Freeze history clocks for this invocation, before per-player engine calls.
    const auto frame_clock = b.globals.history_clock;
    const auto frame_time = b.globals.current_time;
    const auto interval = b.entity.interval, receive_interval = b.entity.receive_interval;
    HistoryResetContext context{};
    if (have_frame_clock_)
        context.previous = HistoryClocks{last_frame_clock_, last_frame_time_};
    context.current = HistoryClocks{frame_clock, frame_time};
    const auto reset_all = [&](const char* reason) {
        for (unsigned slot = 0; slot < 64; ++slot)
            if (auto* owner = b.players.find(slot))
                owner->reset_history(b.records, reason, context);
    };
    const char* invalid = nullptr;
    if (!local) invalid = "no_local_player";
    else if (!std::isfinite(frame_time)) invalid = "invalid_real_time";
    else if (!std::isfinite(interval) || interval <= 0) invalid = "invalid_interval";
    else if (!std::isfinite(receive_interval) || receive_interval <= 0) invalid = "invalid_receive_interval";
    else if (frame_clock == std::numeric_limits<std::int32_t>::min()) invalid = "invalid_server_tick";
    if (invalid) {
        reset_all(invalid);
        have_frame_clock_ = false;
        return;
    }
    const auto rollback = context.previous ?
        history_clock_rollback(*context.previous, *context.current) : nullptr;
    have_frame_clock_ = true;
    last_frame_clock_ = frame_clock;
    last_frame_time_ = frame_time;
    const auto frame_number = b.entity.frame, command_tick = b.entity.command_tick;
    const auto maximum_unlag_ms = b.maximum_unlag_ms;
    const EntityStateRuntime entity{
        b.entity.offsets, b.entity.engine, b.entity.entity_list, interval, receive_interval,
        frame_number, command_tick, b.entity.previous_command, b.entity.current_command,
        b.entity.set_absolute_angles, b.entity.set_absolute_origin, b.entity.set_collision_bounds,
        b.entity.transform_override};
    const auto receive_tick = sample_receive_tick(entity.engine, receive_interval);
    if (receive_tick != std::numeric_limits<std::int32_t>::min())
        context.receive_tick = receive_tick;
    if (rollback)
        reset_all(rollback);
    if (!context.receive_tick) {
        reset_all("invalid_receive_tick");
        return;
    }
    auto* const player_table = b.globals.adjustments.settings_base();
    if (b.globals.animation_reset)
        *b.globals.animation_reset = 0;
    b.configuration.prediction_available = std::uint8_t(history_prediction_available(b.activation));
    bool active = false;
    if (!engine::invoke<bool>(entity.engine, 82) && !engine::invoke<bool>(entity.engine, 93))
        active = *b.activation.recording_enabled || history_configuration_active(b.activation);
    const auto local_index = engine::invoke<std::int32_t>(static_cast<std::byte*>(local) + 8, 10);
    const auto maximum = std::clamp(b.globals.maximum_players, 0, 64);
    HistoryJobQueue queue;
    initialize_history_job_queue(queue);
    for (std::int32_t index = 1; index <= maximum;
         index = std::bit_cast<std::int32_t>(std::uint32_t(index) + 1u)) {
        auto* player_state = b.players.get(std::uint32_t(index));
        if (!player_state)
            continue;
        auto& owner = *player_state;
        auto* player = engine::invoke<void*>(entity.entity_list, 3, index);
        prune_history_records(owner.history, b.records, frame_clock, interval);
        owner.publish_history();
        auto timeline = make_player_history_timeline(owner);
        prune_packet_samples(timeline, frame_clock, interval);
        owner.native.field_238 = timeline.packet_count;
        std::array<std::byte, 0x158> information;
        const char* rejection = nullptr;
        if (!player) rejection = "missing_entity";
        else if (!engine::invoke<bool>(player, 158)) rejection = "not_player";
        else if (!engine::invoke<bool>(b.configuration.engine, 8, index, information.data()))
            rejection = "player_info_failed";
        else if (std::to_integer<unsigned>(information[0x13D])) rejection = "player_info_excluded";
        else if (engine::invoke<bool>(static_cast<std::byte*>(player) + 8, 9)) rejection = "dormant";
        else if (read<std::uint8_t>(player, b.prelude.life_state_9d920e35)) rejection = "life_state";
        else if (read<std::uint8_t>(player, b.prelude.suppressed_cde290d2)) rejection = "suppressed";
        if (rejection) {
            owner.reset_history(b.records, rejection, context);
            continue;
        }
        const auto handle = *engine::invoke<const std::uint32_t*>(player, 2);
        if (owner.history_continuity.active) {
            if (owner.history_continuity.entity != reinterpret_cast<std::uintptr_t>(player))
                owner.reset_history(b.records, "entity_changed", context);
            else if (owner.history_continuity.handle != handle)
                owner.reset_history(b.records, "handle_changed", context);
        }
        auto frame = prepare_cached_history_frame(owner, b.records, player, index == local_index,
                                                  entity, b.prelude, &receive_tick, context);
        if (!frame.ready) {
            owner.reset_history(b.records, frame.rejection, context);
            continue;
        }
        // Preparation can restore simulation time. Observe the tick that will
        // actually be published, not the incoming value before restoration.
        auto continuity = owner.history_continuity;
        const char* segment_reason = nullptr;
        const auto observation = continuity.observe_frame(
            reinterpret_cast<std::uintptr_t>(player), handle, receive_tick, frame.ticks, interval,
            read<Vector>(player, entity.offsets.origin), &segment_reason);
        if (observation == HistoryObservation::rejected) {
            owner.yaw_sequence.clear();
            continue;
        }
        if (observation == HistoryObservation::new_segment) {
            auto segment = context;
            segment.simulation_tick = frame.ticks.last;
            owner.reset_history(b.records, segment_reason, segment);
        }
        owner.history_continuity = continuity;
        const bool visual_rollback = observation == HistoryObservation::visual_rollback;
        const bool new_history_sample = observation == HistoryObservation::advanced ||
                                        observation == HistoryObservation::new_segment;
        const auto old_index = owner.native.resolver_index;
        const auto receive = receive_tick;
        std::uint32_t flags = read<std::int32_t>(&owner.native, 0x1A4) == receive ||
                              (read<std::uint32_t>(player, b.fields.effects_38ca5228) & 8u) ||
                              read<std::uint8_t>(player, b.fields.field_043fa575) !=
                                  read<std::uint8_t>(player, b.fields.field_334b460c);
        if (read<std::int32_t>(&owner.native, 0x1DC) == receive)
            flags |= 8u;
        std::int32_t shot = -1;
        bool accepted_shot = false;
        if (frame.ticks.count > 0) {
            owner.native.flags =
                (owner.native.flags & ~0x10u) | ((owner.native.flags >> 1) & 0x10u);
            const auto handle = read<std::uint32_t>(player, entity.offsets.weapon_handle);
            auto* weapon = handle == UINT32_MAX
                               ? nullptr
                               : engine::invoke<void*>(entity.entity_list, 4, handle);
            if (weapon) {
                const auto tick = time_to_tick(
                    read<float>(weapon, b.fields.weapon_shot_time_0176a381), entity.interval);
                owner.native.flags = (owner.native.flags & ~1u) |
                                     std::uint32_t(tick == subtract(frame.ticks.last, 1) ||
                                                   tick == frame.ticks.last);
                if (history_weapon_is_firearm(
                        read<std::uint16_t>(weapon, b.prelude.weapon_definition_5c9f0fbb)) &&
                    tick > frame.ticks.first && tick <= frame.ticks.last) {
                    owner.native.flags |= 0x20u;
                    flags |= 4u;
                    shot = tick;
                    accepted_shot = true;
                }
            }
            if (!accepted_shot)
                owner.native.flags &= ~0x20u;
        }
        if (read<std::int32_t>(&owner.native, 0x1D4) > 1 && frame.ticks.count) {
            const auto height = engine::invoke<const Vector*>(player, 77)->at(2);
            if (read<float>(&owner.native, 0x11C) != height) {
                write(&owner.native, 0x12C,
                      read<float>(player, entity.offsets.origin + 8) +
                          read<float>(&owner.native, 0x11C));
                write(&owner.native, 0x148,
                      read<float>(player, b.prelude.previous_time_1599541f) + entity.interval);
            }
        }
        if (flags & 1u)
            clear_packets(owner);
        //4340D50C supplies this invocation's saved local player to4339EF8C.
        const rage::TargetBindings targeting{local,
                                             entity.entity_list,
                                             b.targeting.game_type,
                                             b.targeting.teammates_are_enemies,
                                             b.globals.adjustments,
                                             b.targeting.offsets};
        const bool enemy = rage::target_is_enemy(targeting, player);
        const bool bot = information[0x13c] != std::byte{};
        const bool resolver_enabled = *b.configuration.resolver_enabled != 0;
        if (enemy && !bot && resolver_enabled && new_history_sample) {
            owner.yaw_sequence.observe(frame.ticks.last, owner.native.reference_yaw);
        }
        const auto current_layers = read<std::array<AnimationLayerState, 13>>(&owner.native, 0x2FC);
        const auto previous_layers =
            read<std::array<AnimationLayerState, 13>>(&owner.native, 0x468);
        const bool changed = history_animation_layers_changed(current_layers, previous_layers);
        // +468 is the latest received layer set; +2FC is the pre-update copy.
        // Comparing those two on every pass would replay the same layer change.
        const bool visual_layers_changed = !owner.has_published_animation_layers ||
            history_animation_layers_changed(previous_layers, owner.published_animation_layers);
        const bool defensive_packet_event =
            new_history_sample ||
            (visual_rollback &&
             (visual_layers_changed || !owner.defensive_lag.has_highest_sim_tick ||
              owner.defensive_lag.last_receive_tick != receive_tick));
        if (enemy && defensive_packet_event) {
            const AliveLoopSample previous_alive{
                read<float>(&owner.native, 0x448),
                read<float>(&owner.native, 0x444),
                read<std::int32_t>(&owner.native, 0x434)};
            const AliveLoopSample current_alive{
                read<float>(&owner.native, 0x5B4),
                read<float>(&owner.native, 0x5B0),
                read<std::int32_t>(&owner.native, 0x5A0)};
            const auto live_origin = read<Vector>(player, entity.offsets.origin);
            const auto live_velocity = read<Vector>(player, entity.offsets.velocity);
            const auto live_flags =
                read<std::uint32_t>(player, b.velocity.reconstruction.fields.player_flags);
            const bool has_prev = owner.history.count != 0;
            const auto prev_origin = has_prev ? owner.history.at(0).header.origin : live_origin;
            const auto prev_velocity =
                has_prev ? owner.history.at(0).header.velocity : live_velocity;
            const auto prev_flags =
                has_prev ? owner.history.at(0).header.player_flags : live_flags;
            owner.defensive_lag.observe(
                previous_alive, current_alive, frame.ticks.last, receive_tick,
                live_origin, prev_origin, live_velocity, prev_velocity,
                live_flags, prev_flags, has_prev, entity.interval);
            if (visual_rollback && owner.defensive_lag.tickbase_shift_active && owner.history.count) {
                owner.native.flags |= 0x200u;
                write(&owner.native, 0x1D8, receive_tick);
            }
        }
        const auto animation_enabled =
            read<std::uint8_t>(player, b.fields.animation_enabled_8481ea04);
        const auto cached_enabled = read<std::uint8_t>(&owner.native, 0x17C);
        const auto previous_angles = read<Vector>(player, entity.offsets.eye_angles);
        const auto table_offset = std::uint32_t(index) << 5;
        if (enemy && frame.ticks.count) {
            if (owner.history.count) {
                const auto tick = time_to_tick(read<float>(&owner.native, 0x110), entity.interval);
                if (tick < subtract(read<std::int32_t>(&owner.native, 0x168), 1) &&
                    tick < owner.history.at(0).header.simulation_tick) {
                    owner.native.flags |= 0x200u;
                    write(&owner.native, 0x1D8,
                          receive_tick);
                }
            }
        }
        const bool force_body_yaw = !bot && player_table[table_offset + 5] != 0;
        auto& activity = owner.resolver_activity;
        const bool was_active = activity.active();
        const auto& lag = owner.defensive_lag;
        // A >64-unit displacement starts a new history segment. Preserve that
        // signal even though the old origin and the lag state were just reset.
        const bool broke = (segment_reason && std::strcmp(segment_reason, "origin_jump") == 0) ||
                           (defensive_packet_event &&
                            (lag.breaking_lc || lag.tickbase_shift_active || visual_rollback));
        const int span = observation == HistoryObservation::advanced ? frame.ticks.count : 1;
        // A stationary player can look away from the lower body indefinitely.
        // Measure eye-to-eye changes between consecutive observations instead.
        const float turn = owner.has_published_eye_angles
            ? owner.published_eye_angles[1] - owner.native.reference_yaw : 0.f;
        activity.update(bot, enemy && resolver_enabled, new_history_sample, broke,
                        !bot && owner.yaw_sequence.any_jitter(frame.ticks.last), span,
                        entity.interval, turn, read<float>(player, entity.offsets.eye_angles));
        player_table[table_offset + 6] = std::uint8_t(activity.active());
        if (!activity.active()) {
            owner.native.resolver_index = owner.native.resolver_status = 0;
            owner.has_resolver_animation_state = false;
            if (was_active) {
                owner.native.resolver_slots = {};
                owner.movement_confidence = {};
                owner.attempt_confidence = {};
                owner.resolver_state.reset();
                write(&owner.native, 0xA2, std::uint16_t(0));
            }
        }
        if (activity.active() && new_history_sample) {
            const ResolverPlayerId player_id{std::uint32_t(index), handle,
                                             owner.history_continuity.generation};
            owner.resolver_state.observe_yaw(player_id, frame.ticks.last,
                                             owner.native.reference_yaw, (flags & 4u) != 0,
                                             entity.interval);
        }
        if (activity.active() && new_history_sample && frame.ticks.count)
            update_history_environment(
                owner, player, scratch.environment,
                {b.globals.local_origin, frame.ticks.count,
                 std::uint32_t(reinterpret_cast<std::uintptr_t>(&owner.native) + 0x5D4),
                 frame_time},
                b.environment);
        if (enemy)
            publish_history_eye_angles(owner, player, frame.ticks.count != 0,
                                       {bool(player_table[table_offset + 4]),
                                        read<std::int32_t>(player_table, table_offset + 0xC)},
                                       entity);
        capture_history_packet(owner, changed && new_history_sample, player, entity,
                               b.velocity.reconstruction.fields.player_flags, &receive_tick);
        if (index == local_index) {
            clear_history_records(owner.history, b.records);
            owner.publish_history();
            continue;
        }
        float fraction = frame.animation_speed_fraction;
        const bool correct_record = enemy && (activity.active() || force_body_yaw);
        owner.correction_required = correct_record;
        bool record_published = false;
        const auto simulation_time = float(frame.ticks.last) * entity.interval;
        const auto last_animation_time = frame.animation_state
            ? read<float>(frame.animation_state, 0x6C) : simulation_time;
        const auto network_pitch = read<float>(&owner.native, 0x1A8);
        const auto network_yaw = owner.native.reference_yaw;
        const bool finite_angles = std::isfinite(network_pitch) && std::isfinite(network_yaw);
        const bool eye_angles_changed = finite_angles &&
            (!owner.has_published_eye_angles ||
             std::fabs(std::remainder(network_pitch - owner.published_eye_angles[0], 360.0f)) > 0.001f ||
             std::fabs(std::remainder(network_yaw - owner.published_eye_angles[1], 360.0f)) > 0.001f);
        const bool update_visual = finite_angles && animation::remote_animation_update_needed(
            animation_enabled != cached_enabled, visual_layers_changed, frame.ticks.count,
            simulation_time, last_animation_time, eye_angles_changed);
        if (script::diagnostics::animation_enabled() &&
            (new_history_sample || visual_layers_changed || eye_angles_changed || visual_rollback)) {
            char trace[384];
            std::snprintf(trace, sizeof trace,
                "id=%u frame=%d sim=%.6f last=%.6f ticks=%d live=%u cached=%u layers=%d update=%d eye=%.3f net=%.3f pitch=%.3f rollback=%d",
                unsigned(index), entity.frame, double(simulation_time), double(last_animation_time),
                frame.ticks.count, unsigned(animation_enabled), unsigned(cached_enabled),
                int(visual_layers_changed), int(update_visual), double(previous_angles[1]),
                double(owner.native.reference_yaw), double(network_pitch), int(visual_rollback));
            script::diagnostics::animation("network", trace);
        }
        if (update_visual) {
            const auto saved_origin = *engine::invoke<const Vector*>(player, 10);
            set_absolute_origin(player, read<Vector>(player, entity.offsets.origin), entity);
            if (new_history_sample && activity.active())
                update_history_yaw_side(owner, enemy, flags, b.globals.transition_enabled,
                                        b.yaw_side_fmod);
            const auto& publication_source = b.publication;
            const HistoryAnimationPublishBindings publication{
                entity,
                publication_source.fields,
                entity.engine,
                publication_source.local_time_entity,
                &frame_time,
                entity.receive_interval,
                b.globals.animation_reset,
                b.configuration,
                player_table,
                table_offset,
                publication_source.allow_zero_sequence,
                publication_source.movement_exponent,
                publication_source.candidate_attempts,
                publication_source.movement,
                publication_source.power,
                publication_source.arccosine,
                publication_source.atan2, &receive_tick};
            if (!frame.animation_state) {
                owner.has_published_eye_angles = false;
                owner.has_resolver_animation_state = false;
                const auto previous =
                    read<std::uint8_t>(player, b.fields.animation_enabled_8481ea04);
                write(player, b.fields.animation_enabled_8481ea04,
                      read<std::uint8_t>(&owner.native, 0x17C));
                engine::invoke<void>(player, 224);
                write(&owner.native, 0xE0, std::int32_t(-1));
                if (b.globals.animation_reset)
                    *b.globals.animation_reset = 0;
                write(player, b.fields.animation_enabled_8481ea04, previous);
                publish_history_animation_origin(owner, player, saved_origin, publication);
            } else {
                const HistoryAnimationPublishSaved saved{
                    &b.globals.animation_time, b.globals.animation_time, &b.globals.frame_time,
                    b.globals.frame_time, saved_origin};
                b.globals.frame_time = entity.interval;
                const float visual_layer_weight = read<float>(&owner.native, 0x394);
                if (enemy && new_history_sample) {
                    update_history_packet_direction(owner, flags, frame.ticks.last,
                                                    entity.interval);
                    const auto& p = b.velocity.reconstruction;
                    const HistoryVelocityReconstructionBindings physics{b.players,
                                                                        p.trace,
                                                                        entity.entity_list,
                                                                        entity.interval,
                                                                        p.fields,
                                                                        p.cvars,
                                                                        p.classify,
                                                                        p.sequence_name,
                                                                        p.compare_sequence_name,
                                                                        p.jump_sequence_name,
                                                                        p.atan2,
                                                                        p.sine,
                                                                        p.cosine,
                                                                        p.trace_flag,
                                                                        flags};
                    capture_history_velocity(owner, player,
                                             {entity, physics, b.velocity.maximum_velocity_convar,
                                              b.velocity.landing_limit_convar, &receive_tick});
                    void* const resolver_seed_state =
                        (correct_record && owner.has_resolver_animation_state &&
                         owner.resolver_animation_source == frame.animation_state &&
                         owner.resolver_animation_generation == owner.history_continuity.generation)
                            ? static_cast<void*>(owner.resolver_animation_state.data())
                            : frame.animation_state;
                    const auto resolved_max_yaw = maximum_yaw(resolver_seed_state);
                    const float resolved_fraction =
                        resolver_seed_state ? read<float>(resolver_seed_state, 0x11C) : fraction;
                    const auto seed = prepare_history_animation(
                        owner, player, resolver_seed_state, frame.ticks.count, flags, entity,
                        p.fields.player_flags);
                    const auto& resolver_source = b.resolver;
                    const HistoryResolverUpdateBindings resolver{
                        entity,
                        b.configuration,
                        player_table,
                        b.hypotheses.selected_handle,
                        resolver_source.local_time_entity,
                        frame_time,
                        b.globals.animation_time,
                        b.globals.animation_frame,
                        b.globals.shot_angles_active,
                        b.globals.animation_reset,
                        b.globals.local_origin,
                        resolver_source.pending_shots,
                        resolver_source.fields,
                        resolver_source.recoil_scale_convar,
                        physics,
                        resolver_source.animation,
                        resolver_source.environment};
                    const HistoryResolverInput input{old_index, resolved_max_yaw, resolved_fraction,
                                                     table_offset};
                    if (correct_record) {
                        const std::uint8_t saved_reset = b.globals.animation_reset
                                                            ? *b.globals.animation_reset : 0;
                        {
                            HistoryRecordAnimationScope corrected(
                                player, frame.animation_state, entity, b.animation_allocator,
                                resolver_seed_state);
                            const auto result = update_history_resolver(
                                owner, player, corrected.state(), seed, frame.ticks, shot, flags,
                                input, scratch.resolver, resolver);
                            update_history_record_animation(
                                owner, player, corrected.state(), frame.ticks.last, frame.ticks.count,
                                result.speed_fraction, result.animation_publish_layer_weight,
                                flags, saved, publication);
                            corrected.commit(owner);
                            set_absolute_origin(player, saved.absolute_origin, entity);
                            // Finish the record and all its matrices while the corrected pose is live.
                            publish_record(owner, player, frame, active, enemy, changed, flags,
                                           result.speed_fraction, queue, entity, maximum_unlag_ms, true);
                        }
                        record_published = true;
                        if (b.globals.animation_reset)
                            *b.globals.animation_reset = saved_reset;
                        write(player, entity.offsets.eye_angles, previous_angles);
                        b.globals.frame_time = entity.interval;
                        set_absolute_origin(player, read<Vector>(player, entity.offsets.origin), entity);
                    } else {
                        owner.has_resolver_animation_state = false;
                        // Preserve the reconstructed velocity for the normal animation pass.
                        write(player, entity.offsets.velocity, seed.velocity);
                    }
                }
                publish_history_animation(owner, player, frame.animation_state, frame.ticks.last,
                                           visual_layer_weight, saved, publication);
            }
            owner.published_animation_layers = previous_layers;
            owner.has_published_animation_layers = true;
        }
        if (new_history_sample && !record_published)
            publish_record(owner, player, frame, active, enemy, changed, flags, fraction, queue, entity, maximum_unlag_ms);
        publish_history_final_angles(player, previous_angles, entity,
                                     b.fields.angle_interpolation_fac21eaf);
    }
    if (queue.begin != queue.end) {
        HistoryProfileScope profile(HistoryStage::wait);
        dispatch_history_jobs(queue, b.jobs);
    }
    // dispatch_history_jobs joins the batch (including allocation-failure inline work).
    // Only now can completed worker storage enter or replace a live ring slot.
    commit_pending();
}
} // namespace skeet::lagcomp
