#pragma once
#include "skeet/esp/projection.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <vector>

namespace skeet::esp::world_detail {
struct FieldPoint {
    Vector3 position;
    float distance;
};
struct GrowingFire {
    Vector3 position;
    float radius;
};
inline void build_fire_footprint(std::span<const GrowingFire> cells,
                                 std::vector<Vector3>& triangles, std::vector<Vector3>& outline) {
    triangles.clear();
    outline.clear();
    if (cells.empty())
        return;
    constexpr float step = 7.f;
    float left = cells.front().position.x, right = left, top = cells.front().position.y,
          bottom = top;
    for (const auto& cell : cells) {
        left = std::min(left, cell.position.x - cell.radius);
        right = std::max(right, cell.position.x + cell.radius);
        top = std::min(top, cell.position.y - cell.radius);
        bottom = std::max(bottom, cell.position.y + cell.radius);
    }
    const auto extent_x = (right - left) / step, extent_y = (bottom - top) / step;
    if (!(extent_x <= 160.f && extent_y <= 160.f))
        return;
    left -= step;
    top -= step;
    const auto width = static_cast<int>(std::ceil(extent_x)) + 3;
    const auto height = static_cast<int>(std::ceil(extent_y)) + 3;
    std::vector<FieldPoint> field_points(std::size_t(width) * height);
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            field_points[std::size_t(y) * width + x] = {{left + x * step, top + y * step, 0.f},
                                                        INFINITY};
    // Only the inside and the adjacent grid diagonal can be used by clipping.
    for (const auto& cell : cells) {
        const float reach = cell.radius + 2.f * step;
        const int x0 = std::max(0, int((cell.position.x - reach - left) / step));
        const int y0 = std::max(0, int((cell.position.y - reach - top) / step));
        const int x1 = std::min(width - 1, int((cell.position.x + reach - left) / step) + 1);
        const int y1 = std::min(height - 1, int((cell.position.y + reach - top) / step) + 1);
        for (int y = y0; y <= y1; ++y)
            for (int x = x0; x <= x1; ++x) {
                auto& p = field_points[std::size_t(y) * width + x];
                const auto dx = p.position.x - cell.position.x, dy = p.position.y - cell.position.y;
                const auto d = std::sqrt(dx * dx + dy * dy) - cell.radius;
                if (d < p.distance) {
                    p.distance = d;
                    p.position.z = cell.position.z + 2.f;
                }
            }
    }
    const auto blend = [](Vector3 a, Vector3 b, float t) {
        return Vector3{std::lerp(a.x, b.x, t), std::lerp(a.y, b.y, t), std::lerp(a.z, b.z, t)};
    };
    const auto clip_triangle = [&](std::array<FieldPoint, 3> input) {
        std::array<Vector3, 4> polygon;
        std::array<Vector3, 2> boundary;
        unsigned n = 0, crossings = 0;
        for (std::size_t i = 0; i < 3; ++i) {
            const auto& a = input[i];
            const auto& b = input[(i + 1) % 3];
            if (a.distance <= 0.f)
                polygon[n++] = a.position;
            if ((a.distance <= 0.f) != (b.distance <= 0.f)) {
                const auto point =
                    blend(a.position, b.position, a.distance / (a.distance - b.distance));
                polygon[n++] = boundary[crossings++] = point;
            }
        }
        for (unsigned i = 2; i < n; ++i)
            triangles.insert(triangles.end(), {polygon[0], polygon[i - 1], polygon[i]});
        if (crossings == 2)
            outline.insert(outline.end(), boundary.begin(), boundary.end());
    };
    for (int y = 1; y < height; ++y)
        for (int x = 1; x < width; ++x) {
            const auto i = std::size_t(y) * width + x;
            const auto& a = field_points[i - width - 1];
            const auto& b = field_points[i - width];
            const auto& c = field_points[i];
            const auto& d = field_points[i - 1];
            if (std::min({a.distance, b.distance, c.distance, d.distance}) > 0.f)
                continue;
            // Merge full, coplanar interior tiles into one horizontal strip.
            const auto flat = [&](const FieldPoint& v) {
                return v.distance <= 0.f && v.position.z == a.position.z;
            };
            if (flat(a) && flat(b) && flat(c) && flat(d)) {
                auto j = i;
                while (x + 1 < width && flat(field_points[j + 1]) &&
                       flat(field_points[j + 1 - width])) {
                    ++x;
                    ++j;
                }
                const auto& upper = field_points[j - width].position;
                const auto& lower = field_points[j].position;
                triangles.insert(triangles.end(),
                                 {a.position, upper, lower, a.position, lower, d.position});
            } else {
                clip_triangle({a, b, c});
                clip_triangle({a, c, d});
            }
        }
}

} // namespace skeet::esp::world_detail
