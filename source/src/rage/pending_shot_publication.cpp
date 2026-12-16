#include "skeet/rage/acquisition.hpp"
#include "skeet/rage/shot_log_extrapolation.hpp"
#include "skeet/rage/shot_log_animation.hpp"
#include "skeet/events/engine_event.hpp"
#include "skeet/rage/pending_shot_publication.hpp"
#include "skeet/rage/feedback_owner.hpp"
#include "skeet/engine/interface_call.hpp"
#include "skeet/misc/logs.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <emmintrin.h>

namespace skeet::rage {
namespace {
template <class T> T field(const void* object, std::ptrdiff_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}
template <class T> void field(void* object, std::ptrdiff_t offset, const T& value) noexcept {
    std::memcpy(static_cast<std::byte*>(object) + offset, &value, sizeof value);
}
std::uint32_t bits(float value) noexcept {
    return std::bit_cast<std::uint32_t>(value);
}
float real(std::uint32_t value) noexcept {
    return std::bit_cast<float>(value);
}
std::int32_t integer(std::uint32_t value) noexcept {
    return std::bit_cast<std::int32_t>(value);
}
bool weapon_prefix(const char* name) noexcept {
    constexpr char prefix[] = "weapon_";
    // Native774FB8A0 is msvcrt!_strnicmp, not the case-sensitive strncmp.
    for (std::size_t index = 0; index < 7; ++index) {
        auto value = static_cast<unsigned char>(name[index]);
        if (value >= 'A' && value <= 'Z')
            value = static_cast<unsigned char>(value + ('a' - 'A'));
        if (value != static_cast<unsigned char>(prefix[index]))
            return false;
    }
    return true;
}
bool convar_nonzero(const void* object) noexcept {
    for (;;) {
        const auto parent = field<const void*>(object, 0x1c);
        if (parent == object)
            break;
        object = parent;
    }
    return field<std::uint32_t>(object, 0x30) !=
           std::uint32_t(reinterpret_cast<std::uintptr_t>(object));
}
ShotFeedbackRecord& append_pending_shot(ShotFeedbackState& state) {
    const auto count = state.pending.size();
    if (count == state.pending.capacity()) {
        //43406E18 grows by1 for an empty queue and2*size otherwise. Its copy
        // constructor433D68DA copies34 prefix words plus the complete1190
        // state, leaving the allocation's zeroed eight-byte prefix hole.
        std::vector<ShotFeedbackRecord> grown;
        grown.reserve(count ? count * 2 : 1);
        grown.resize(count + 1);
        for (std::size_t index = 0; index < count; ++index)
            lagcomp::copy_construct_evaluation(grown[index], state.pending[index]);
        state.pending.swap(grown);
    } else
        state.pending.emplace_back();
    auto& result = state.pending.back();
    std::memset(&result, 0, sizeof result);
    state.events.has_pending_shots = true;
    return result;
}
ShotFeedbackRecord* append_current_pending_shot(const PendingShotPublicationBindings& bindings) {
    auto* owner = bindings.active;
    if (!owner || !bindings.recording_enabled)
        return nullptr;
    return &append_pending_shot(*feedback_owner_state(owner));
}
void capture_weapon_bullet(void* system, std::uint16_t identifier, void* destination) {
    if (!system) {
        // Exact immutable4346F1B8 table, used by the original null-system path.
        constexpr std::array<std::uint32_t, 7> native_default{
            0x26U, 0x40200000U, 0x46000000U, 0x3f7ae148U, 0x3fd33333U, 0x42a00000U, 1U};
        std::memcpy(destination, native_default.data(), sizeof native_default);
        return;
    }
    const auto* data = engine::invoke<const void*>(system, 2, std::uint32_t(identifier));
    field(destination, 0, identifier);
    field(destination, 4, field<std::uint32_t>(data, 0x100));
    field(destination, 8, field<std::uint32_t>(data, 0x10c));
    field(destination, 12, field<std::uint32_t>(data, 0x110));
    field(destination, 16, field<std::uint32_t>(data, 0xf8));
    const auto damage = field<std::uint32_t>(data, 0xf0);
    auto converted = _mm_cvtsi32_sd(_mm_setzero_pd(), integer(damage));
    converted = _mm_add_sd(converted, _mm_set_sd((damage >> 31) ? 4294967296.0 : 0.0));
    field(destination, 20, bits(_mm_cvtss_f32(_mm_cvtsd_ss(_mm_setzero_ps(), converted))));
    field(destination, 24, field<std::uint32_t>(data, 0xfc));
}
void write_mode_yaw(client::NativePlayerStateLayout& owner,
                    const lagcomp::EvaluationState& source, bool jittering) noexcept {
    const auto mode = source.record.header.resolver_index;
    const auto yaw = source.record.header.player_history_1ac;
    if (mode == 1) {
        field(&owner, 0x3c, yaw);
        if (!jittering)
            field(&owner, 0x60, real(yaw) + 180.0f);
    } else if (mode == 2) {
        field(&owner, 0x60, yaw);
        if (!jittering)
            field(&owner, 0x3c, real(yaw) + 180.0f);
    }
}
}

void capture_shot_weapon_bullet(void* system, std::uint16_t identifier,
                                client::CommandBullet& destination) {
    capture_weapon_bullet(system, identifier, &destination);
}

bool shot_capture_target(ShotFeedbackRecord& destination, const lagcomp::EvaluationState& source,
                         const RageVector& origin, std::uint8_t low_flags,
                         const PendingShotPublicationBindings& bindings,
                         const lagcomp::HistoryContinuity* identity) {
    const auto index = source.words[1];
    bindings.players.get(index);
    auto* target = engine::invoke<void*>(bindings.entity_list, 3, index);
    if (!target)
        return false;
    const auto handle = *engine::invoke<const std::uint32_t*>(target, 2);
    if (identity) {
        const auto* cached = bindings.players.find(index);
        if (!cached || !identity->matches(cached->history_continuity) ||
            identity->entity != reinterpret_cast<std::uintptr_t>(target) || identity->handle != handle)
            return false;
    }
    destination.words[0] = (destination.words[0] & ~1U) | low_flags;
    destination.words[6] =
        std::uint32_t(lagcomp::time_to_tick(*bindings.prediction_time, *bindings.interval));
    for (std::size_t axis = 0; axis < 3; ++axis)
        destination.words[9 + axis] = bits(origin[axis]);
    destination.words[12] =
        std::uint32_t(std::int32_t(field<std::int16_t>(target, bindings.offsets.model_index)));
    destination.words[13] = field<std::uint32_t>(target, bindings.offsets.hitbox_set);
    std::memcpy(&destination.state, &source, sizeof source);
    return true;
}

namespace {
void update_selection_log(ShotLogSnapshot& snapshot, const lagcomp::EvaluationState& source,
                           const PendingShotPublicationBindings& bindings, int extrapolation_ticks) {
    snapshot.target = int(source.words[1]);
    snapshot.target_armor = snapshot.target_helmet = -1;
    if (bindings.ballistics) {
        const auto entity = bindings.ballistics->entity(snapshot.target);
        if (entity) {
            const auto info = bindings.ballistics->entity_info(entity);
            if (info.virtual_278 && !info.dormant) {
                snapshot.target_armor = info.armor;
                snapshot.target_helmet = info.helmet;
            }
        }
    }
    snapshot.expected_hitgroup = integer(source.words[12]);
    snapshot.expected_damage = integer(source.words[10]);
    snapshot.last_known_health = integer(source.words[2]);
    snapshot.requested_tick = integer(source.words[45]);
    snapshot.pose_tick = source.record.header.simulation_tick;
    snapshot.record_known = true;
    if (const auto* target = bindings.players.find(source.words[1]))
        capture_extrapolation_log(snapshot, extrapolation_ticks, source.record.header.origin,
                                      target->history);
    else
        snapshot.extrapolation_ticks = std::max(extrapolation_ticks, 0);
    snapshot.animation_evidence.reset(); snapshot.animation_desync = false;
    snapshot.shot_context_captured = false;
    snapshot.target_any_jitter = false;
    snapshot.target_two_way_jitter = false;
    snapshot.defensive_tickbase = false;
    snapshot.defensive_breaking_lc = false;
    snapshot.defensive_fake_update = false;
    snapshot.shot_phase = 0;
    if (const auto* target = bindings.players.find(source.words[1])) {
        capture_animation_log(snapshot, source.record, target->history);
        snapshot.shot_context_captured = true;
        const bool resolver_matches =
            target->history_continuity.active &&
            target->resolver_state.matches_continuity(target->history_continuity.handle,
                                                      target->history_continuity.generation);
        snapshot.target_any_jitter =
            target->yaw_sequence.any_jitter() ||
            (resolver_matches && target->resolver_state.jittering);
        snapshot.target_two_way_jitter =
            target->yaw_sequence.fast_jitter() ||
            target->yaw_sequence.alternating(source.record.header.simulation_tick);
        snapshot.defensive_tickbase = target->defensive_lag.tickbase_shift_active;
        snapshot.defensive_breaking_lc = target->defensive_lag.breaking_lc;
        snapshot.defensive_fake_update = target->defensive_lag.fake_update;
        if (resolver_matches) {
            const ResolverPlayerId pid{
                source.words[1], target->history_continuity.handle,
                target->history_continuity.generation};
            snapshot.shot_phase =
                target->resolver_state.phase_for_tick(pid, source.record.header.simulation_tick);
        }
    }
    snapshot.desync = rage::shot_desync(source.record.header.player_history_1ac,
            source.record.header.animation_yaw);
    for (unsigned axis = 0; axis < 3; ++axis)
        snapshot.aim_point[axis] = real(source.words[3 + axis]);
    snapshot.origin_log = {};
    events::EngineEventPlayers player_names(bindings.engine_client, nullptr);
    snapshot.name = events::player_log_name(snapshot.target, player_names).data();
}
}

bool publish_pending_shot(const client::CommandFrame& frame, const lagcomp::EvaluationState& source,
                          std::int32_t shot_index, const PendingShotPublicationBindings& bindings,
                          std::int32_t extrapolation_ticks,
                          const AcquisitionEvaluation* selection, const client::Command* command) {
    if (!bindings.active || !bindings.recording_enabled ||
        (command && command->number != frame.command_number_ac))
        return false;
    ShotFeedbackRecord shot{};
    shot.words[1] = std::uint32_t(frame.command_number_ac);
    shot.words[3] = std::uint32_t(frame.command_number_ac);
    shot.words[4] = bits(*bindings.current_time);
    shot.words[2] = std::uint32_t(engine::invoke<std::int32_t>(bindings.engine_client, 205));
    shot.words[5] = std::uint32_t(shot_index);
    shot.words[14] = 0x4dc70629U;
    shot.words[15] = 0x09bfc248U;
    if (frame.weapon_address) {
        auto* weapon = reinterpret_cast<void*>(std::uintptr_t(frame.weapon_address));
        if (const auto* name = engine::invoke<const char*>(weapon, 459))
            shot.words[14] = events::event_hash(name);
        if (const auto* name = engine::invoke<const char*>(weapon, 143))
            shot.words[15] = events::event_hash(weapon_prefix(name) ? name + 7 : name);
        shot.words[7] = *engine::invoke<const std::uint32_t*>(weapon, 2);
        shot.words[8] = convar_nonzero(bindings.life_count_convar) ? UINT32_MAX :
            field<std::uint32_t>(weapon, bindings.offsets.life_count) - 1U;
        capture_weapon_bullet(bindings.weapon_system, std::uint16_t(frame.weapon_id_d8),
                              shot.words.data() + 27);
        shot.words[21] = frame.field_100;
        shot.words[22] = bits(minimum_number(1.0f, frame.inaccuracy_c4));
        shot.words[23] = bits(frame.spread_d0);
        for (std::size_t axis = 0; axis < 3; ++axis)
            shot.words[24 + axis] = bits(frame.recoil_angles_9c[axis]);
    } else {
        shot.words[7] = UINT32_MAX;
        shot.words[8] = UINT32_MAX;
    }
    if (!shot_capture_target(shot, source, frame.origin_dc, 0, bindings,
                              selection ? &selection->selected_history : nullptr))
        return false;
    auto* appended = append_current_pending_shot(bindings);
    if (!appended)
        return false;
    *appended = shot;
    if (const auto* target = bindings.players.find(source.words[1]);
        target && target->history_continuity.active) {
        const ResolverPlayerId shot_player_id{
            source.words[1], target->history_continuity.handle,
            target->history_continuity.generation};
        const auto phase = target->resolver_state.phase_for_tick(
            shot_player_id, source.record.header.simulation_tick);
        feedback_owner_state(bindings.active)->resolver_feedback.capture(
            ResolverFeedbackGuard::key(shot.words[1], shot.words[5]),
            {source.words[1], target->history_continuity.handle,
             target->history_continuity.generation, source.record.header.simulation_tick,
             source.record.header.resolver_index, source.record.header.resolver_mode},
            selection && command ? shot_time_flags(selection->backtrack_audit, command->number,
                selection->requested_tick, source.record.header.simulation_tick) : std::nullopt,
            phase);
    }
    auto& log_book = feedback_owner_state(bindings.active)->shot_log;
    if (log_book.enabled()) {
        auto snapshot = log_book.draft;
        if (snapshot.command != frame.command_number_ac) snapshot = {};
        snapshot.command = frame.command_number_ac;
        snapshot.id = shot_index;
        update_selection_log(snapshot, source, bindings, extrapolation_ticks);
        snapshot.shot_origin = frame.origin_dc;
        snapshot.sent_tick = command ? command->tick : 0;
        if (selection) snapshot.backtrack_audit = selection->backtrack_audit;
        snapshot.weapon = shot.words[14];
        snapshot.hurt_weapon = shot.words[15];
        snapshot.published_at = ShotLogBook::now();
        if (snapshot.delay_known && log_book.delay.active)
            snapshot.delay_ms += std::max(0.0, (snapshot.published_at - log_book.delay.last) * 1000.0);
        log_book.searches[unsigned(snapshot.target) & 63U] = {};
        log_book.add(std::move(snapshot));
    }
    log_book.draft = {};
    log_book.delay.reset();
    auto& player = *bindings.players.get(source.words[1]);
    if (player.resolver_activity.bypass()) return true;
    const auto mode = source.record.header.resolver_index;
    field(&player.native, 0x14 + std::uint32_t(mode) * 0x24, bits(*bindings.current_time));
    const bool target_jittering =
        player.yaw_sequence.any_jitter() ||
        (player.history_continuity.active &&
         player.resolver_state.matches_continuity(player.history_continuity.handle,
                                                  player.history_continuity.generation) &&
         player.resolver_state.jittering);
    write_mode_yaw(player.native, source, target_jittering);
    // Publication is not feedback. Wait for the actual shot ray before
    // rejecting a pose; a pending high-chance shot has not missed yet.
    return true;
}
bool refresh_pending_shot_selection(const client::CommandFrame& frame, const client::Command& command,
                                     const AcquisitionEvaluation& selection,
                                     const PendingShotPublicationBindings& bindings) {
    auto* feedback = feedback_owner_state(bindings.active);
    if (!feedback || !bindings.recording_enabled)
        return true;
    if (command.number != frame.command_number_ac)
        return false;
    auto found = feedback->pending.end();
    for (auto it = feedback->pending.begin(); it != feedback->pending.end(); ++it) {
        if (it->words[1] != std::uint32_t(command.number)) continue;
        if (found != feedback->pending.end()) return false;
        found = it;
    }
    if (found == feedback->pending.end())
        return false;
    auto replacement = *found;
    if (!shot_capture_target(replacement, selection.native, frame.origin_dc, 1, bindings,
                              &selection.selected_history))
        return false;
    const auto& history = selection.selected_history;
    const auto& record = selection.record.header;
    const auto key = ResolverFeedbackGuard::key(replacement.words[1], replacement.words[5]);
    std::optional<std::uint8_t> refreshed_phase;
    if (const auto* target = bindings.players.find(selection.native.words[1]);
        target && target->history_continuity.active) {
        const ResolverPlayerId shot_player_id{
            selection.native.words[1], history.handle, history.generation};
        refreshed_phase =
            target->resolver_state.phase_for_tick(shot_player_id, record.simulation_tick);
    }
    if (!feedback->resolver_feedback.replace(key,
        {selection.native.words[1], history.handle, history.generation, record.simulation_tick,
         record.resolver_index, record.resolver_mode},
        shot_time_flags(selection.backtrack_audit, command.number, selection.requested_tick,
                        record.simulation_tick),
        refreshed_phase))
        return false;
    *found = replacement;
    if (auto* snapshot = feedback->shot_log.find(command.number, integer(replacement.words[5]))) {
        // Buffered repair has its own search. Never assign the original
        // command's timings or rejection counts to the replacement selection.
        snapshot->search_known = false;
        if (snapshot->target != int(selection.native.words[1])) {
            snapshot->delay_known = false;
            snapshot->delay_ms = 0;
        }
        update_selection_log(*snapshot, selection.native, bindings,
                             selection.extrapolated ? selection.extrapolation_ticks : 0);
        snapshot->shot_origin = frame.origin_dc;
        snapshot->sent_tick = command.tick;
        snapshot->backtrack_audit = selection.backtrack_audit;
    }
    return true;
}

}
