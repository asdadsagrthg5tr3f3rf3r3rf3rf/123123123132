#pragma once
// Source-owned diagnostics only: no native record/layout or gameplay writes.
#include "skeet/config.hpp"
#include "skeet/lagcomp/backtrack_range_audit.hpp"
#include "skeet/misc/logs.hpp"
#include <array>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>
#include <memory>
#include <optional>

namespace skeet::rage {
inline const char* shot_log_hitgroup(int group) noexcept {
    constexpr const char* names[]{"body", "head", "chest", "stomach", "left arm",
                                 "right arm", "left leg", "right leg", "neck"};
    return group >= 0 && group < 9 ? names[group] : "unknown";
}
inline std::string shot_log_integer(std::int64_t value) {
    return std::to_string(value);
}
inline std::string shot_log_real(double value, const char* suffix = "") {
    if (!std::isfinite(value)) return "n/a";
    char text[96];
    std::snprintf(text, sizeof text, "%.1f%s", value, suffix);
    return text;
}
inline std::string shot_log_name(std::string_view input) {
    std::string result(input.substr(0, 127));
    for (char& c : result)
        if (static_cast<unsigned char>(c) < 32 || c == 127) c = ' ';
    return result.empty() ? "unknown" : result;
}
inline constexpr float shot_origin_mismatch_threshold = 0.5f;
struct ShotOriginLog {
    std::optional<double> saved_to_packet;
    std::optional<double> packet_to_impact;
    bool packet_origin_used = false;
    bool unmatched_packet = false;
};
inline ShotOriginLog measure_shot_origins(const std::array<float, 3>& saved,
                                          const std::array<float, 3>* packet,
                                          const std::array<float, 3>* impact_origin,
                                          bool packet_origin_used, bool unmatched_packet) noexcept {
    ShotOriginLog result;
    result.unmatched_packet = unmatched_packet;
    if (!packet || unmatched_packet)
        return result;
    const auto distance = [](const auto& a, const auto& b) -> std::optional<double> {
        for (std::size_t axis = 0; axis != 3; ++axis)
            if (!std::isfinite(a[axis]) || !std::isfinite(b[axis]))
                return std::nullopt;
        return std::hypot(double(a[0]) - b[0], double(a[1]) - b[1], double(a[2]) - b[2]);
    };
    result.saved_to_packet = distance(saved, *packet);
    if (!result.saved_to_packet)
        return result;
    result.packet_origin_used = packet_origin_used;
    if (impact_origin)
        result.packet_to_impact = distance(*packet, *impact_origin);
    return result;
}
struct AnimationLogEvidence;
struct ShotLogSnapshot {
    bool valid = false, fired = false, resolved = false, hit_logged = false;
    int command = 0, id = 0, target = 0, expected_hitgroup = -1, expected_damage = -1;
    int last_known_health = -1, requested_tick = 0, pose_tick = 0, client_tick = 0;
    std::uint32_t weapon = 0, hurt_weapon = 0;
    bool timing_known = false, record_known = false, delay_known = false;
    int sent_tick = 0;
    int target_armor = -1, target_helmet = -1;
    std::array<float, 3> shot_origin{}, aim_point{};
    float yaw = 0;
    double delay_ms = 0, published_at = 0;
    std::uint64_t publication_order = 0;
    std::string name;
    int extrapolation_ticks = 0, anchor_tick = 0, anchor_receive_tick = 0;
    std::array<float, 3> extrapolated_origin{}, anchor_origin{};
    bool anchor_known = false, position_error_known = false, extrapolation_error = false;
    float position_error = 0;
    ShotOriginLog origin_log{};
    std::shared_ptr<const AnimationLogEvidence> animation_evidence;
    bool animation_desync = false;
    lagcomp::BacktrackRangeAudit backtrack_audit{};

};
// Delay is continuous final-candidate availability -> local shot commit.
// It is NOT RTT, feedback latency, or a claim about time spent in one gate.
struct ShotLogDelay {
    int command = 0, target = 0, health = 0;
    std::uint32_t weapon = 0;
    const void* identity = nullptr;
    double began = 0, last = 0;
    bool active = false;
    void reset() noexcept { *this = {}; }
    double observe(int cmd, int index, const void* entity, std::uint32_t item,
                   int hp, double now) noexcept {
        const auto gap = std::int64_t(cmd) - command;
        if (!index || !entity || !std::isfinite(now)) { reset(); return 0; }
        if (!active || target != index || identity != entity || weapon != item ||
            hp > health || gap < 0 || gap > 1 || now < last) {
            began = now;
        }
        command = cmd; target = index; identity = entity; weapon = item;
        health = hp; last = now; active = true;
        return std::max(0.0, (now - began) * 1000.0);
    }
};
// Labels are local diagnostic categories, not authoritative server verdicts.
inline const char* shot_log_miss_reason(unsigned reason, unsigned flags, bool ray_known,
                                       bool correction_evidence = false) noexcept {
    if (reason == 3) return "no matched fire before death";
    if (reason == 4) return "unregistered shot";
    if (reason == 2 && ray_known) return "prediction error";
    // validate_shot_record sets four independent bits: 0x2 expired window,
    // 0x4 timing mismatch, 0x8 history discontinuity and 0x10 missing tick.
    if (flags & 0x1Eu) return "backtrack failure";
    if (!ray_known) return "insufficient shot data";
    if (reason == 1) return "spread / obstruction";
    if (reason == 0 && correction_evidence) return "correction";
    return "insufficient shot data";
}
inline std::string shot_log_metadata(const ShotLogSnapshot* shot) {
    std::string bt = "n/a", angle = "n/a", delay = "n/a";
    if (shot && shot->valid) {
        angle = std::isfinite(shot->yaw) ?
            shot_log_real(std::remainder(double(shot->yaw), 360.0), "deg") : "n/a";
        if (shot->timing_known)
            bt = shot_log_integer(std::int64_t(shot->client_tick) - shot->requested_tick) + " ticks";
        if (shot->delay_known) delay = shot_log_real(shot->delay_ms, "ms");
    }
    return " (bt: " + bt + ", angel: " + angle + ", delay: " + delay + ")";
}
inline std::string format_registered_shot(std::string_view name, int group,
                                        int damage, int remaining, const ShotLogSnapshot* shot,
                                        bool ambiguous = false) {
    // Actual first, expected in parentheses only when different and unambiguous.
    if (ambiguous || !shot || !shot->valid) shot = nullptr;
    std::string hitgroup = shot_log_hitgroup(group);
    std::string dealt = shot_log_integer(damage);
    if (shot) {
        if (shot->expected_hitgroup >= 0 && group != shot->expected_hitgroup)
            hitgroup += "(" + std::string(shot_log_hitgroup(shot->expected_hitgroup)) + ")";
        if (shot->expected_damage >= 0 && damage != shot->expected_damage)
            dealt += "(" + shot_log_integer(shot->expected_damage) + ")";
    }
    return "Registered shot in " + shot_log_name(name) + "\xE2\x80\x99s " + hitgroup +
        " for " + dealt + " (remaining: " + shot_log_integer(remaining) + ")" +
        shot_log_metadata(shot);
}
inline std::string format_missed_shot(const ShotLogSnapshot& shot, unsigned reason,
                                     unsigned flags, bool ray_known,
                                     bool correction_evidence = false) {
    if (reason == 3)
        return "Shot outcome unknown for " + shot_log_name(shot.name) +
            " (no matched fire before death)" + shot_log_metadata(&shot);
    const std::string damage = shot.expected_damage >= 0 ? shot_log_integer(shot.expected_damage) : "n/a";
    const std::string hp = shot.last_known_health >= 0 ?
        shot_log_integer(shot.last_known_health) : "n/a";
    // Misses have no actual hurt values; do not fabricate actual(expected) pairs.
    if (shot.origin_log.unmatched_packet)
        ray_known = false;
    const char* cause = shot_log_miss_reason(reason, flags, ray_known, correction_evidence);
    if (reason <= 2 && shot.origin_log.unmatched_packet)
        cause = "insufficient shot data";
    else if (reason == 2) {
        const auto& origins = shot.origin_log;
        cause = "insufficient shot data";
        if (ray_known && origins.saved_to_packet) {
            if (origins.packet_origin_used && *origins.saved_to_packet > shot_origin_mismatch_threshold)
                cause = "prediction error";
            else if (origins.packet_to_impact)
                cause = "impact reconstruction mismatch";
        }
    }
    if (shot.extrapolation_error && shot.extrapolation_ticks > 0 && reason == 0 &&
        ray_known && correction_evidence && !(flags & 0x1Eu))
        cause = "extrapolation error";
    if (shot.animation_desync && shot.animation_evidence && shot.extrapolation_ticks == 0 &&
        reason == 0 && ray_known && correction_evidence && !(flags & 0x1Eu))
        cause = "animation desync";
    return std::string("Missed shot due to ") + cause +
        " in " + shot_log_name(shot.name) + "\xE2\x80\x99s " + shot_log_hitgroup(shot.expected_hitgroup) +
        " for " + damage + " (remaining: " + hp + ")" + shot_log_metadata(&shot);
}
class ShotLogBook {
public:
    ConfigRegistries* configuration = nullptr; // borrowed, outlives the source runtime
    ShotLogDelay delay;
    ShotLogSnapshot draft;
    static double now() noexcept {
        return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }
    bool enabled() const noexcept {
        if (!configuration) return false;
        auto* node = find_config(configuration->descriptors, 0x0CE14F5Au);
        if (!node) return false;
        auto* descriptor = static_cast<ConfigDescriptor*>(node);
        return descriptor->type == ConfigType::boolean &&
            static_cast<BooleanConfig*>(descriptor)->value != 0;
    }
    void clear() noexcept {
        for (auto& shot : shots_) shot = {};
        cursor_ = 0; next_order_ = 0; delay.reset(); draft = {};
    }
    void add(ShotLogSnapshot shot) {
        shot.valid = true;
        shot.publication_order = next_order_++;
        shots_[cursor_++ % shots_.size()] = std::move(shot);
    }
    void cancel(int command) noexcept {
        for (auto& shot : shots_)
            if (shot.valid && shot.command == command && !shot.fired)
                shot = {};
        if (draft.command == command)
            draft = {};
    }
    ShotLogSnapshot* find(int command, int id) noexcept {
        for (auto& shot : shots_)
            if (shot.valid && shot.command == command && shot.id == id) return &shot;
        return nullptr;
    }
    // Engine weapon_fire is ordered, but player_hurt has no command/shot id.
    // Never pick an arbitrary snapshot when more than one can explain a hurt.
    void confirm_fire(std::uint32_t weapon, double time) noexcept {
        ShotLogSnapshot* best = nullptr;
        for (auto& shot : shots_)
            if (live(shot, time) && !shot.fired && shot.weapon == weapon &&
                (!best || shot.publication_order < best->publication_order)) best = &shot;
        if (best) best->fired = true;
    }
    // A fire event is assigned FIFO by weapon hash. Physical-ray diagnostics
    // require this snapshot to be the only unresolved fired shot of that weapon.
    bool uniquely_fired(int command, int id, double time) noexcept {
        auto* wanted = find(command, id);
        if (!wanted || !live(*wanted, time) || !wanted->fired || wanted->resolved)
            return false;
        unsigned count = 0;
        for (const auto& shot : shots_)
            if (live(shot, time) && shot.fired && !shot.resolved && shot.weapon == wanted->weapon)
                ++count;
        return count == 1;
    }
    struct Match { ShotLogSnapshot* shot = nullptr; bool ambiguous = false; };
    Match match_hit(int target, std::uint32_t weapon, double time) noexcept {
        (void)target;
        ShotLogSnapshot* single = nullptr;
        unsigned count = 0;
        for (auto& shot : shots_)
            if (live(shot, time) && shot.fired && !shot.resolved && shot.hurt_weapon == weapon) {
                single = &shot;
                ++count;
            }
        // Target preference is not proof: a bullet aimed at B can hit A.
        // More than one eligible fire is ambiguous even if targets differ.
        return count == 1 ? Match{single, false} : Match{nullptr, count > 1};
    }
private:
    static bool live(const ShotLogSnapshot& shot, double time) noexcept {
        return shot.valid && std::isfinite(time) && time >= shot.published_at &&
               time - shot.published_at <= 2.0;
    }
    std::array<ShotLogSnapshot, 150> shots_{};
    std::size_t cursor_ = 0;
    std::uint64_t next_order_ = 0;
};
// Shared by the production feedback callback and portable contract tests.
inline void log_missed_shot(ShotLogBook& book, misc::NormalLog& output,
                            ShotLogSnapshot fallback, unsigned reason,
                            unsigned flags, bool ray_known, bool correction_evidence = false) {
    if (!book.enabled()) return;
    auto* snapshot = book.find(fallback.command, fallback.id);
    if (!snapshot) snapshot = &fallback;
    if (!snapshot->hit_logged && !snapshot->resolved)
        output.write(format_missed_shot(*snapshot, reason, flags, ray_known, correction_evidence));
    snapshot->resolved = true;
}
} // namespace skeet::rage
