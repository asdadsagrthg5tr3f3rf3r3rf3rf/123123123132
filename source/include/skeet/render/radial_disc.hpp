#pragma once
#include "skeet/render_queue.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <numbers>

namespace skeet::ui {
struct DiscRing {
    float radius;
    std::uint32_t color;
};

inline void draw_radial_disc(RenderQueue& queue, Point center, std::span<const DiscRing> rings) {
    if (rings.empty())
        return;
    struct Vertex {
        float x, y;
        std::uint32_t color;
    };
    static_assert(sizeof(Vertex) == 12);
    const int segments = std::clamp(int(std::ceil(rings.back().radius * 1.8f)), 24, 96);
    for (std::size_t ring = 0; ring < rings.size(); ++ring) {
        const auto outer = rings[ring];
        const auto inner = ring ? rings[ring - 1] : DiscRing{0.f, outer.color};
        const auto count = std::uint32_t(2 * (segments + 1) + 2);
        auto* data = queue.append(8, 4 + count * sizeof(Vertex));
        std::memcpy(data, &count, 4);
        data += 4;
        for (int i = 0; i <= segments; ++i) {
            const float a = 2.f * std::numbers::pi_v<float> * float(i % segments) / segments;
            const float x = std::cos(a), y = std::sin(a);
            for (int side = 0; side < 2; ++side) {
                const auto& band = side ? outer : inner;
                const Vertex vertex{float(center.x) + x * band.radius,
                                    float(center.y) + y * band.radius,
                                    desaturate_color(band.color, queue.desaturate)};
                const int copies = (i == 0 && side == 0) || (i == segments && side == 1) ? 2 : 1;
                for (int copy = 0; copy < copies; ++copy) {
                    std::memcpy(data, &vertex, sizeof vertex);
                    data += sizeof vertex;
                }
            }
        }
    }
}

inline void draw_rarity_dot(RenderQueue& queue, Point center, float scale, std::uint32_t color) {
    const float radius = std::max(3.f, 3.25f * scale);
    const DiscRing rings[]{{radius - 0.6f, color}, {radius + 0.6f, color & 0x00ffffffu}};
    draw_radial_disc(queue, center, rings);
}
}
