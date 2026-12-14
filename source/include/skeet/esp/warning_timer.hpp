#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

namespace skeet::esp::warning_timer {
inline float remaining(float start, float end, float now) noexcept {
    if (!(end > start) || !std::isfinite(now))
        return 0.f;
    return std::clamp((end - now) / (end - start), 0.f, 1.f);
}
inline float smooth_distance(float previous, float distance, float dt) noexcept {
    if (dt < 0.f || dt >= .3f)
        return distance;
    return std::lerp(previous, distance, -std::expm1(-dt / .08f));
}
inline std::uint32_t icon_ink(float distance, bool hot) noexcept {
    const auto t =
        hot && std::isfinite(distance) ? std::clamp(1.f - distance / 400.f, 0.f, 1.f) : 0.f;
    const auto k = t * t * (3.f - 2.f * t);
    const auto green = std::uint32_t(255.5f - 210.f * k);
    const auto blue = std::uint32_t(255.5f - 206.f * k);
    return 0xf20000ffu | (green << 8) | (blue << 16);
}
struct PointF {
    float x, y;
};
inline PointF direction(float fraction, float along) noexcept {
    // At full duration both endpoints are at six o'clock. The midpoint
    // stays at twelve o'clock as the left and right ends recede.
    const auto a = (2.f * along - 1.f) * std::numbers::pi_v<float> * fraction;
    return {std::sin(a), -std::cos(a)};
}
}
