#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <optional>

namespace skeet::lagcomp {
class YawSequence {
    std::array<float, 4> yaw_{};
    unsigned count_ = 0;
    int tick_ = 0;
public:
    void clear() noexcept { count_ = 0; }

    void observe(int tick, float yaw) noexcept {
        if (!std::isfinite(yaw)) { clear(); return; }
        yaw = std::remainder(yaw, 360.f);
        if (count_ && tick == tick_) {
            if (std::fabs(std::remainder(yaw - yaw_.back(), 360.f)) <= 0.01f) return;
            clear();
            return;
        }
        if (std::int64_t(tick) - tick_ != 1) clear();
        for (unsigned i = 1; i < yaw_.size(); ++i) yaw_[i-1] = yaw_[i];
        yaw_.back() = yaw;
        if (count_ < yaw_.size()) ++count_;
        tick_ = tick;
    }

    bool alternating(int tick) const noexcept {
        if (count_ != yaw_.size() || tick != tick_) return false;
        const auto delta = [&](unsigned a, unsigned b) {
            return std::fabs(std::remainder(yaw_[a] - yaw_[b], 360.f));
        };
        return delta(0, 2) <= 8 && delta(1, 3) <= 8 &&
               delta(0, 1) >= 30 && delta(1, 2) >= 30 && delta(2, 3) >= 30;
    }

    std::optional<unsigned> attempt(int tick, float lower_body_yaw, float limit) const noexcept {
        if (!alternating(tick) || !std::isfinite(lower_body_yaw) ||
            !std::isfinite(limit) || limit <= 0 || limit > 180) return {};
        const float delta = std::remainder(lower_body_yaw - yaw_.back(), 360.f);
        if (!std::isfinite(delta)) return {};
        const std::array<float, 3> errors{std::fabs(delta),
            std::fabs(std::remainder(delta + limit, 360.f)), std::fabs(std::remainder(delta - limit, 360.f))};
        unsigned best = 0;
        for (unsigned i = 1; i < errors.size(); ++i)
            if (errors[i] < errors[best]) best = i;
        for (unsigned i = 0; i < errors.size(); ++i)
            if (i != best && errors[i] - errors[best] < 1.f) return {};
        return best;
    }
};
}
