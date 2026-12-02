#pragma once
#include <array>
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
class ResolverFeedbackGuard {
    struct Entry {
        ResolverShotIdentity identity;
        std::uint64_t sequence;
        bool consumed = false;
    };
    std::unordered_map<std::uint64_t, Entry> pending_;
    std::array<std::uint64_t, 65> applied_{};
    std::uint64_t sequence_ = 0;
public:
    static std::uint64_t key(std::uint32_t command, std::uint32_t id) noexcept {
        return (std::uint64_t(command) << 32) | id;
    }
    void capture(std::uint64_t key, ResolverShotIdentity identity) {
        // An ambiguous/reused pending key must never authorize feedback.
        if (auto found = pending_.find(key); found != pending_.end()) {
            found->second.consumed = true;
            return;
        }
        pending_.emplace(key, Entry{identity, ++sequence_, false});
    }
    bool replace(std::uint64_t key, ResolverShotIdentity identity) {
        auto found = pending_.find(key);
        if (found == pending_.end()) {
            capture(key, identity);
            return true;
        }
        if (found->second.consumed)
            return false;
        found->second.identity = identity;
        return true;
    }
    bool matches(std::uint64_t key, const ResolverShotIdentity& current) const {
        const auto found = pending_.find(key);
        return current.target > 0 && current.target < applied_.size() &&
            current.handle != UINT32_MAX && found != pending_.end() &&
            !found->second.consumed && found->second.identity == current &&
            found->second.sequence > applied_[current.target];
    }
    bool consume(std::uint64_t key, const ResolverShotIdentity& current) {
        if (!matches(key, current)) return false;
        auto& entry = pending_.at(key);
        entry.consumed = true;
        applied_[current.target] = entry.sequence;
        return true;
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
