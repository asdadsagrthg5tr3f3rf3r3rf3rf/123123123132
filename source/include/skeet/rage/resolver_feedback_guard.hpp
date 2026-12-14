#pragma once
#include "skeet/lagcomp/backtrack_range_audit.hpp"
#include <array>
#include <cmath>
#include <optional>
#include <cstdint>
#include <unordered_map>

namespace skeet::rage {
// Source-only metadata: no changes to native shot or LagRecord layouts.
struct ResolverShotIdentity {
    std::uint32_t target = 0, handle = UINT32_MAX;
    std::uint64_t generation = 0;
    std::int32_t tick = 0;
    std::uint8_t mode = 0, attempt = 0;
    bool operator==(const ResolverShotIdentity&) const = default;
};
inline std::optional<unsigned> shot_time_flags(const lagcomp::BacktrackRangeAudit& audit,
                                               int command, int requested, int prepared) noexcept {
    const auto& timing = audit.selection;
    if (!audit.captured || audit.command_number != command || !audit.selection_succeeded ||
        !timing.adaptive || !timing.window_valid || timing.arrival_tick <= 0 || !std::isfinite(timing.interval) ||
        timing.interval <= 0 || !std::isfinite(timing.correction_seconds))
        return std::nullopt;
    unsigned flags = 0;
    if (requested < timing.window_first || requested > timing.window_last) flags |= 2U;
    const double age = (std::int64_t(timing.arrival_tick) - requested) * double(timing.interval);
    if (std::abs(age - timing.correction_seconds) > 0.2) flags |= 4U;
    if (timing.adaptive && requested != prepared) flags |= 0x10U;
    return flags;
}
class ResolverFeedbackGuard {
    struct Entry {
        ResolverShotIdentity identity;
        std::uint64_t sequence;
        bool consumed = false;
        std::optional<unsigned> time_flags;
        std::optional<std::uint8_t> shot_phase;
    };
    std::unordered_map<std::uint64_t, Entry> pending_;
    std::array<std::uint64_t, 65> applied_{};
    std::uint64_t sequence_ = 0;
public:
    static std::uint64_t key(std::uint32_t command, std::uint32_t id) noexcept {
        return (std::uint64_t(command) << 32) | id;
    }
    void capture(std::uint64_t key, ResolverShotIdentity identity,
                 std::optional<unsigned> time_flags = std::nullopt,
                 std::optional<std::uint8_t> shot_phase = std::nullopt) {
        // An ambiguous/reused pending key must never authorize feedback.
        if (auto found = pending_.find(key); found != pending_.end()) {
            found->second.consumed = true;
            return;
        }
        pending_.emplace(key, Entry{identity, ++sequence_, false, time_flags, shot_phase});
    }
    bool replace(std::uint64_t key, ResolverShotIdentity identity,
                 std::optional<unsigned> time_flags = std::nullopt,
                 std::optional<std::uint8_t> shot_phase = std::nullopt) {
        auto found = pending_.find(key);
        if (found == pending_.end()) {
            capture(key, identity, time_flags, shot_phase);
            return true;
        }
        if (found->second.consumed)
            return false;
        found->second.identity = identity;
        found->second.time_flags = time_flags;
        if (shot_phase.has_value())
            found->second.shot_phase = shot_phase;
        return true;
    }
    std::optional<std::uint64_t> captured_generation(std::uint64_t key) const {
        const auto found = pending_.find(key);
        if (found == pending_.end()) return std::nullopt;
        return found->second.identity.generation;
    }
    std::optional<unsigned> time_flags(std::uint64_t key) const {
        const auto found = pending_.find(key);
        return found == pending_.end() ? std::nullopt : found->second.time_flags;
    }
    std::optional<std::uint8_t> shot_phase(std::uint64_t key) const {
        const auto found = pending_.find(key);
        return found == pending_.end() ? std::nullopt : found->second.shot_phase;
    }
    const char* snapshot_mismatch(std::uint64_t key, const ResolverShotIdentity& current) const {
        if (!current.target || current.target >= applied_.size()) return "invalid_target";
        if (current.handle == UINT32_MAX) return "invalid_handle";
        const auto found = pending_.find(key);
        if (found == pending_.end()) return "missing_snapshot";
        const auto& entry = found->second;
        if (entry.consumed) return "consumed_or_invalidated";
        if (entry.identity.target != current.target) return "target_changed";
        if (entry.identity.handle != current.handle) return "handle_changed";
        if (entry.identity.generation != current.generation) return "history_changed";
        if (entry.identity.tick != current.tick) return "tick_changed";
        if (entry.identity.mode != current.mode) return "mode_changed";
        if (entry.identity.attempt != current.attempt) return "snapshot_attempt_changed";

        return nullptr;
    }
    bool superseded(std::uint64_t key, const ResolverShotIdentity& current) const {
        return pending_.at(key).sequence <= applied_[current.target];
    }
    const char* mismatch(std::uint64_t key, const ResolverShotIdentity& current) const {
        if (const auto reason = snapshot_mismatch(key, current)) return reason;
        return superseded(key, current) ? "superseded" : nullptr;
    }
    bool account(std::uint64_t key, const ResolverShotIdentity& current) {
        if (snapshot_mismatch(key, current)) return false;
        auto& entry = pending_.at(key);
        entry.consumed = true;
        auto& latest = applied_[current.target];
        if (entry.sequence > latest) latest = entry.sequence;
        return true;
    }
    bool matches(std::uint64_t key, const ResolverShotIdentity& current) const {
        return !mismatch(key, current);
    }
    bool consume(std::uint64_t key, const ResolverShotIdentity& current) {
        return matches(key, current) && account(key, current);
    }
    void invalidate(std::uint64_t key) {
        if (const auto it = pending_.find(key); it != pending_.end())
            it->second.consumed = true;
    }
    void erase(std::uint64_t key) { pending_.erase(key); }
    void clear() { pending_.clear(); applied_.fill(0); }
};
struct ResolverMissEvidence {
    bool matched_fire = false, impact = false, intersection = false;
    bool ready = false, valid_record = false, living_target = false;
    bool clear_path = false;
    bool permits_feedback() const noexcept {
        return matched_fire && impact && intersection && ready &&
            valid_record && living_target && clear_path;
    }
};
}
