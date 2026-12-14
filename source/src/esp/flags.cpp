#include "skeet/esp/flag_table_initializer.hpp"
#include "skeet/esp/config.hpp"
#include "skeet/client/player_state.hpp"
#include "detail.hpp"
#include "flag_table_detail.hpp"
#include <cmath>

namespace skeet::esp {
using namespace detail;

FlagEntry detail::initial_flag_entry(std::size_t index) noexcept { //43485097 values
    switch (index) {
    case 0:
        return {1, 0xC8FFFFFFu, u"H"};
    case 1:
        return {2, 0xC8FFFFFFu, u"K"};
    case 2:
        return {4, 0xC8FFFFFFu, u"HK"};
    case 3:
        return {8, 0xD2E1B43Cu, u"ZOOM"};
    case 4:
        return {0x10, 0xD2E1B43Cu, u"BLIND"};
    case 5:
        return {0x20, 0xD2E1B43Cu, u"RELOAD"};
    case 6:
        return {0x40, 0xFF3200FFu, u"C4"};
    case 7:
        return {0x80, 0xFF3200FFu, u"VIP"};
    case 8:
        return {0x100, 0xFF3200FFu, u"DEFUSE"};
    case 9:
        return {0x200, 0xC8FFFFFFu, u"FD"};
    case 10:
        return {0x400, 0xFF3200FFu, u"PIN"};
    case 11:
        return {0x800, 0xC8FFFFFFu, u"HIT"};
    case 12:
        return {0x1000, 0xC8FFFFFFu, u"O"};
    case 13:
        return {0x2000, 0xC8FFFFFFu, u"X"};
    case 14:
        return {0x20000, 0xFF3200FFu, u"X"};
    case 15:
        return {flag_mask_resolved, 0xFF50E178u, u"RESOLVED"};
    case 16:
        return {flag_mask_resolving, 0xFF32DCFFu, u"RESOLVING"};
    default:
        return {0, 0, u""};
    }
}

std::uint32_t resolver_indicator_flag_mask(ResolverIndicatorState state) noexcept {
    if (state == ResolverIndicatorState::resolved)
        return flag_mask_resolved;
    if (state == ResolverIndicatorState::resolving)
        return flag_mask_resolving;
    return 0u;
}

ResolverIndicatorState evaluate_resolver_indicator(const client::PlayerState& cached,
                                                   const ResolverIndicatorInput& input) noexcept {
    if (!input.is_enemy || cached.resolver_activity.bypass())
        return ResolverIndicatorState::none;
    if (!input.rage_enabled || !input.resolver_enabled || input.dormant || input.force_body_yaw)
        return ResolverIndicatorState::resolving;
    const auto* newest = cached.history.find(0);
    if (!newest)
        return ResolverIndicatorState::resolving;
    const auto& header = newest->header;
    if (!(header.flags & 4u))
        return ResolverIndicatorState::resolving;
    if ((header.flags & 0x200u) || cached.defensive_lag.tickbase_shift_active ||
        cached.defensive_lag.breaking_lc || cached.defensive_lag.fake_update)
        return ResolverIndicatorState::resolving;
    if (input.has_live_simulation_tick) {
        const auto tick_delta = sub(input.live_simulation_tick, header.simulation_tick);
        if (tick_delta < 0 || tick_delta > 16)
            return ResolverIndicatorState::resolving;
    }

    const std::uint8_t mode = header.resolver_index;
    if (mode != 1u && mode != 2u)
        return ResolverIndicatorState::resolving;
    if (cached.native.resolver_index != mode)
        return ResolverIndicatorState::resolving;
    const std::uint8_t live_attempt = cached.native.resolver_slots[mode].attempt % 3u;
    if ((header.resolver_mode % 3u) != live_attempt)
        return ResolverIndicatorState::resolving;

    const bool continuity_valid =
        cached.history_continuity.active && cached.history_continuity.handle != 0xFFFFFFFFu;
    const ResolverPlayerId player_id{
        input.entity_index > 0 ? std::uint32_t(input.entity_index) : 0u,
        cached.history_continuity.handle, cached.history_continuity.generation};
    const bool resolver_matches =
        continuity_valid && cached.resolver_state.matches_player(player_id);
    if (resolver_matches && cached.resolver_state.consecutive_misses > 0u)
        return ResolverIndicatorState::resolving;

    const bool any_jitter =
        cached.yaw_sequence.any_jitter() || (resolver_matches && cached.resolver_state.jittering);

    // Proof 1: Direct Target-resolved Layer-6 displacement fit (same 0x20u bit
    // used by Prefer body aim disablers -> Target resolved), additionally gated
    // on unique seed separation and current-tick freshness.
    const bool movement_resolved =
        continuity_valid && !any_jitter && input.correction_active && (header.flags & 0x20u) != 0 &&
        (header.player_flags & 1u) != 0 && header.resolver_state == 2u &&
        cached.native.resolver_status == 2u && cached.movement_confidence.strictly_unique &&
        cached.movement_confidence.generation == cached.history_continuity.generation &&
        cached.movement_confidence.simulation_tick == header.simulation_tick;
    if (movement_resolved)
        return ResolverIndicatorState::resolved;

    // Proof 2: Fresh shared exact real yaw for the active round.
    const bool shared_yaw_resolved =
        !any_jitter && header.resolver_state == 3u && cached.native.resolver_status == 3u &&
        input.has_rule_time && std::isfinite(input.rule_time) &&
        cached.native.shared_rule_time == input.rule_time && cached.native.shared_yaw_tick > 0 &&
        sub(header.simulation_tick, cached.native.shared_yaw_tick) >= 0 &&
        sub(header.simulation_tick, cached.native.shared_yaw_tick) <= 64;
    if (shared_yaw_resolved)
        return ResolverIndicatorState::resolved;

    // Proof 3: Ray-verified hit confirmation with both alternative poses
    // eliminated and fresh same-motion confidence (rejects body-overlap hits,
    // stale confirmations, motion-class transitions, and non-2-way jitter).
    if (!resolver_matches || !cached.attempt_confidence.active ||
        cached.attempt_confidence.generation != cached.history_continuity.generation)
        return ResolverIndicatorState::resolving;

    const unsigned current_motion = resolver_runtime::AttemptConfidence::motion_class(
        header.velocity[0], header.velocity[1], header.player_flags);
    if (current_motion >= 3u)
        return ResolverIndicatorState::resolving;

    auto slot_strictly_confirmed = [&](std::uint8_t phase) noexcept -> bool {
        const auto& slot = cached.resolver_state.phases[mode][phase];
        if (!slot.confirmed || !slot.has_decision)
            return false;
        const std::uint8_t chosen = slot.current_attempt % 3u;
        if (slot.blacklist[chosen])
            return false;
        for (unsigned a = 0; a < 3u; ++a) {
            if (a != chosen && !slot.blacklist[a])
                return false;
        }
        return cached.attempt_confidence.score(mode, chosen, current_motion) >= 0.25f;
    };

    const std::uint8_t active_phase =
        cached.resolver_state.phase_for_tick(player_id, header.simulation_tick);
    if (!any_jitter) {
        if (cached.resolver_state.current_phase != active_phase)
            return ResolverIndicatorState::resolving;
        const auto& active_slot = cached.resolver_state.phases[mode][active_phase];
        if (slot_strictly_confirmed(active_phase) &&
            (active_slot.current_attempt % 3u) == live_attempt)
            return ResolverIndicatorState::resolved;
        return ResolverIndicatorState::resolving;
    }

    const bool clean_two_way_jitter =
        cached.yaw_sequence.fast_jitter() || cached.yaw_sequence.alternating(header.simulation_tick);
    if (!clean_two_way_jitter)
        return ResolverIndicatorState::resolving;
    const auto& active_slot = cached.resolver_state.phases[mode][active_phase];
    if (slot_strictly_confirmed(0u) && slot_strictly_confirmed(1u) &&
        (active_slot.current_attempt % 3u) == live_attempt)
        return ResolverIndicatorState::resolved;

    return ResolverIndicatorState::resolving;
}
std::array<FlagEntry, 18> default_flag_entries() noexcept {
    std::array<FlagEntry, 18> table;
    for (std::size_t index = 0; index < table.size(); ++index)
        table[index] = detail::initial_flag_entry(index);
    return table;
}

float reload_cycle(const AnimationLayer& layer) noexcept { // 0x433CEFB3
    if (layer.count >= 1 && layer.weight != 0.0f && layer.activity == 0x3C7)
        return layer.cycle;
    return 1.0f;
}

bool correction_pending(const RecordHistory& h) noexcept { // 0x4334D33C
    if (!h.correction_count)
        return false;
    const auto& slot = h.corrections[h.correction_index % 6];
    return slot.counter < sub(slot.limit, 1);
}

bool fake_duck(const RecordHistory& h, float amount, float speed) noexcept { // 0x433D1FFD
    return h.count >= 2 && sub(h.ticks[h.first & 31], h.ticks[(h.first + 1) & 31]) > 2 &&
           amount > 0.0f && amount < 1.0f && speed == 8.0f;
}

std::uint32_t active_flags(const PlayerFlagState& p) noexcept { // 0x43417468
    std::uint32_t flags = 0;
    if (p.game_mode != 2) {
        flags = (p.helmet ? 1u : 0u) | (p.armor > 0 ? 2u : 0u);
        if (flags == 3)
            flags = 4;
    }
    if (!p.dormant) {
        if (p.scoped)
            flags |= 8;
        if (p.flash_alpha > 20.0f)
            flags |= 0x10;
        if (p.vip)
            flags |= 0x80;
        if (p.team == 3 && p.defusing)
            flags |= 0x100;
        if (fake_duck(p.history, p.duck_amount, p.duck_speed))
            flags |= 0x200;
        if (p.weapon_valid) {
            if (p.ammunition != -1 && reload_cycle(p.animation) != 1.0f)
                flags |= 0x20;
            if (p.weapon_kind == 9 && p.pin_pulled)
                flags |= 0x400;
        }
    }
    if (p.entity_index == p.bomb_owner_index)
        flags |= 0x40;
    // The engine time vcall returns through x87; the original rounds the
    // extended quotient to float only after adding 0.5.
    const auto now = truncate(
        float(static_cast<long double>(p.engine_time) / static_cast<long double>(p.tick_interval) +
              0.5L));
    const auto difference = sub(p.last_hit_tick, now);
    const auto magnitude = difference < 0 ? sub(0, difference) : difference;
    if (magnitude <= 16)
        flags |= 0x800;
    if (p.on_shot_enabled) {
        if (p.target_is_player && p.local_player_present && !p.local_player_disallowed &&
            p.on_shot_extra_enabled)
            flags |= 0x1000;
        if (p.history.count) {
            const auto tick = truncate(p.simulation_time / p.simulation_tick_interval + 0.5f);
            if (tick < p.history.ticks[p.history.first & 31])
                flags |= 0x20000;
            else if (correction_pending(p.history))
                flags |= 0x2000;
        }
    }
    flags |= resolver_indicator_flag_mask(p.resolver_indicator);
    return flags;
}

void draw_flags(ui::RenderQueue& q, Point& cursor, i32 height, std::uint32_t mask,
                std::span<const FlagEntry, 18> table) { // 0x4340A7AA..0x4340A818
    if (!mask)
        return;
    for (const auto& entry : table) {
        if (!(entry.mask & mask))
            continue;
        q.text(cursor.x, cursor.y, entry.color, 4, 0, entry.text);
        cursor.y = add(cursor.y, height);
    }
}

void draw_flags(ui::RenderQueue& q, Point& cursor, i32 height, std::uint32_t mask,
                const FlagTable& table) { //4340A7AA..4340A818
    if (!mask)
        return;
    for (std::size_t index = 0; index < 18; ++index) {
        const auto& row = table.rows()[index];
        if (!(row.mask & mask))
            continue;
        q.text(cursor.x, cursor.y, row.color, 4, 0, table.text(index));
        cursor.y = add(cursor.y, height);
    }
}

void draw_configured_flags(ui::RenderQueue& q, Point& cursor, i32 height, std::uint32_t mask,
                           std::span<const FlagEntry, 18> table, const OverlayConfig& config) {
    for (std::size_t i = 0; i < table.size(); ++i) {
        const auto& entry = table[i];
        if (!(entry.mask & mask) || (i < player_flag_count && !config.flag_enabled[i].value))
            continue;
        const auto color = i < player_flag_count ? config.flag_colors[i].value : entry.color;
        q.text(cursor.x, cursor.y, color, 4, 0, entry.text);
        cursor.y = add(cursor.y, height);
    }
}
void draw_configured_flags(ui::RenderQueue& q, Point& cursor, i32 height, std::uint32_t mask,
                           const FlagTable& table, const OverlayConfig& config) {
    for (std::size_t i = 0; i < table.rows().size(); ++i) {
        const auto& row = table.rows()[i];
        if (!(row.mask & mask) || (i < player_flag_count && !config.flag_enabled[i].value))
            continue;
        const auto color = i < player_flag_count ? config.flag_colors[i].value : row.color;
        q.text(cursor.x, cursor.y, color, 4, 0, table.text(i));
        cursor.y = add(cursor.y, height);
    }
}
} // namespace skeet::esp
