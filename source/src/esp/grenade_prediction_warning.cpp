#include "skeet/esp/warning_timer.hpp"
#include "skeet/esp/grenade_prediction.hpp"
#include "skeet/render/backend.hpp"
#include "detail.hpp"
#include "skeet/render/radial_disc.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <immintrin.h>

namespace skeet::esp {
namespace {
float clamp(float value, float low, float high) {
    return _mm_cvtss_f32(
        _mm_min_ss(_mm_max_ss(_mm_set_ss(value), _mm_set_ss(low)), _mm_set_ss(high)));
}
std::int32_t truncate(float value) {
    return _mm_cvttss_si32(_mm_set_ss(value));
}
std::int32_t nearest(float value) {
    return _mm_cvtss_si32(_mm_set_ss(value));
}
std::int32_t edge(std::int32_t value, std::int32_t size) {
    const auto maximum = std::bit_cast<std::int32_t>(std::uint32_t(size) - 50u);
    if (maximum < 50)
        return maximum;
    return std::clamp(value, 50, maximum);
}
float separation(Vector3 a, Vector3 b) {
    const auto x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return std::sqrt((x * x + y * y) + z * z);
}
float ease(float fraction) {
    const auto t = clamp(fraction, 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}
std::uint32_t shade(std::uint32_t color, float opacity) {
    return (color & 0x00ffffffu) | (std::uint32_t(float(color >> 24) * opacity + 0.5f) << 24);
}
}
bool project_grenade_warning(const Projection& projection, Vector3 position, Point& point,
                             bool& in_front) noexcept {
    const auto& m = projection.matrix;
    auto w = (position.x * m[12] + m[13] * position.y) + position.z * m[14] + m[15];
    if (w == 0.0f) {
        point = {truncate(projection.horizontal_scale), truncate(projection.vertical_scale * 2.0f)};
        return false;
    }
    in_front = true;
    if (w < 0.0f) {
        w = -w;
        in_front = false;
    }
    const auto reciprocal = 1.0f / w;
    const auto horizontal = ((position.y * m[1] + position.x * m[0]) + position.z * m[2]) + m[3];
    const auto vertical = ((position.y * m[5] + position.x * m[4]) + position.z * m[6]) + m[7];
    point = {nearest((reciprocal * horizontal - -1.0f) * projection.horizontal_scale),
             nearest((1.0f - vertical * reciprocal) * projection.vertical_scale)};
    return true;
}
namespace {
void draw_countdown(ui::RenderQueue& q, Point center, float radius, float fraction, float opacity) {
    if (!(fraction > 0.f))
        return;
    constexpr float half = 1.15f, fringe = .8f;
    const auto ink = ui::desaturate_color(shade(0xfffafafau, opacity), q.desaturate);
    const auto clear = ink & 0x00ffffffu;
    struct Vertex {
        float x, y;
        std::uint32_t color;
    };
    static_assert(sizeof(Vertex) == 12);
    const auto segments = std::clamp(int(std::ceil(80.f * fraction)), 2, 80);
    const auto batch = [&](std::uint32_t op, std::uint32_t count) {
        auto* bytes = q.append(op, 4 + count * sizeof(Vertex));
        std::memcpy(bytes, &count, 4);
        return bytes + 4;
    };
    auto* data = batch(8, 3u * (2u * (segments + 1) + 2u));
    const auto vertex = [&](Vertex v) {
        std::memcpy(data, &v, sizeof v);
        data += sizeof v;
    };
    const auto quad = [&](Vertex a, Vertex b, Vertex c, Vertex d) {
        vertex(a);
        vertex(b);
        vertex(c);
        vertex(c);
        vertex(b);
        vertex(d);
    };
    const auto band = [&](float t) {
        auto n = warning_timer::direction(fraction, t);
        const auto at = [&](float width, std::uint32_t color) {
            return Vertex{center.x + (radius + width) * n.x, center.y + (radius + width) * n.y,
                          color};
        };
        return std::array{at(-half - fringe, clear), at(-half, ink), at(half, ink),
                          at(half + fringe, clear)};
    };
    // Three strips (inner feather, solid arc, outer feather) with degenerate
    // endpoints prevent bridges when the backend batches consecutive strips.
    std::array<std::array<Vertex, 4>, 81> samples;
    for (int i = 0; i <= segments; ++i)
        samples[i] = band(float(i) / segments);
    for (int k = 0; k < 3; ++k) {
        vertex(samples[0][k]);
        for (int i = 0; i <= segments; ++i) {
            vertex(samples[i][k]);
            vertex(samples[i][k + 1]);
        }
        vertex(samples[segments][k + 1]);
    }
    if (fraction >= 1.f)
        return;
    data = batch(7, 2u * 8u * 9u);
    for (int end : {0, 1}) {
        const auto n = warning_timer::direction(fraction, float(end));
        const Vertex pivot{center.x + radius * n.x, center.y + radius * n.y, ink};
        const auto cap = [&](int i, float r, std::uint32_t color) {
            const float a = float(i) * (end ? 1.f : -1.f) * std::numbers::pi_v<float> / 8.f;
            return Vertex{pivot.x + r * (n.x * std::cos(a) - n.y * std::sin(a)),
                          pivot.y + r * (n.y * std::cos(a) + n.x * std::sin(a)), color};
        };
        auto inner = cap(0, half, ink), outer = cap(0, half + fringe, clear);
        for (int i = 1; i <= 8; ++i) {
            auto a = cap(i, half, ink), b = cap(i, half + fringe, clear);
            vertex(pivot);
            vertex(inner);
            vertex(a);
            quad(inner, a, outer, b);
            inner = a;
            outer = b;
        }
    }
}
struct FixedWarningView {
    const GrenadeWarningFrame& frame;
    GrenadeWarningTexture image;
    std::int32_t width() const {
        return frame.width;
    }
    std::int32_t height() const {
        return frame.height;
    }
    float now() const {
        return (float(frame.tick_count) * frame.tick_interval - frame.tick_interval) +
               frame.interpolation * frame.tick_interval;
    }
    float opacity() const {
        return 1.f;
    }
    float start(float creation) const { return creation; }
    float icon_distance(float distance) const {return distance;}
    GrenadeWarningTexture texture(GrenadeKind) const {
        return image;
    }
};
struct LiveWarningView {
    const GrenadeWarningLiveFrame& frame;
    std::int32_t width() const {
        return frame.renderer.screen_width;
    }
    std::int32_t height() const {
        return frame.renderer.screen_height;
    }
    float now() const {
        return (float(frame.tick_count) * frame.tick_interval - frame.tick_interval) +
               frame.interpolation * frame.tick_interval;
    }
    float opacity() const {
        return frame.opacity;
    }
    float start(float creation) const { return std::max(creation,frame.first_seen); }
    float icon_distance(float distance) const {return frame.icon_distance < 0 ? distance : frame.icon_distance;}
    GrenadeWarningTexture texture(GrenadeKind kind) const {
        auto image = kind == GrenadeKind::explosive                      ? frame.explosive_texture
                     : kind == GrenadeKind::smoke && frame.smoke_texture ? *frame.smoke_texture
                                                                         : frame.fire_texture;
        if (image.texture != 0xffffffffu)
            frame.renderer.texture_size(image.texture, &image.width, &image.height);
        return image;
    }
};
template <class View>
void warning(ui::RenderQueue& queue, const Projection& projection,
             const GrenadeWarningRecord& record, float distance, const View& view) {
    if (!(distance <= 400.0f))
        return;
    const auto width = view.width(), height = view.height();
    Point point{};
    bool front = false;
    if (!project_grenade_warning(projection, record.position, point, front))
        return;
    if (!front)
        point.y = height;
    point = {edge(point.x, width), edge(point.y, height)};
    const float opacity = ease((400.f - distance) / 65.f) * view.opacity();
    if (opacity <= 0.f)
        return;
    const float now = view.now();
    const float left = warning_timer::remaining(view.start(record.creation_time),record.end_time,now);
    if (left <= 0.f) return;
    constexpr float radius = 32.f;
    const auto saved_depth = queue.get_depth();
    queue.set_depth(0.5f);
    const ui::DiscRing bands[]{
        {radius - 2.f, shade(0xff242424u, opacity)},  {radius - 0.6f, shade(0xff444444u, opacity)},
        {radius + 0.5f, shade(0xa0565656u, opacity)}, {radius + 2.4f, shade(0x465b5b5bu, opacity)},
        {radius + 5.f, shade(0x19646464u, opacity)},  {radius + 9.f, 0x00646464u}};
    ui::draw_radial_disc(queue, point, bands);
    draw_countdown(queue, point, radius, left, opacity);

    const auto texture = view.texture(record.kind);
    const bool hot = record.kind == GrenadeKind::explosive || record.kind == GrenadeKind::molotov ||
                     record.kind == GrenadeKind::incendiary;
    const auto ink = shade(warning_timer::icon_ink(view.icon_distance(distance), hot), opacity);
    if (texture.texture != UINT32_MAX && texture.width > 0 && texture.height > 0) {
        const auto scale = std::min(34.f / float(texture.width), 22.f / float(texture.height));
        queue.texture({point.x - int(texture.width * scale / 2.f),
                       point.y - int(texture.height * scale / 2.f) - 7, texture.texture, ink, 0, 0,
                       texture.width, texture.height, 1, scale});
    } else {
        const auto glyph = record.kind == GrenadeKind::smoke       ? u"S"
                           : record.kind == GrenadeKind::explosive ? u"HE"
                                                                   : u"M";
        queue.text(point.x, point.y - 7, ink, 0x18 | ui::grenade_badge_font_flag, 0, glyph);
    }
    const auto tenths = std::int32_t(clamp(record.end_time - now, 0.f, 60.f) * 10.f + 0.5f);
    const auto label =
        record.kind == GrenadeKind::explosive
            ? detail::decimal(truncate(clamp(record.damage, 0.f, 999.f)))
            : detail::decimal(tenths / 10) + u"." + detail::decimal(tenths % 10) + u"s";
    queue.text(point.x, point.y + 15, shade(0xf2ffffffu, opacity),
               0x18 | ui::grenade_badge_font_flag, 0, label);
    queue.set_depth(saved_depth);
}
}
void draw_grenade_warning(ui::RenderQueue& queue, const Projection& projection,
                          const GrenadeWarningRecord& record, float distance,
                          const GrenadeWarningFrame& frame, GrenadeWarningTexture image) {
    warning(queue, projection, record, distance, FixedWarningView{frame, image});
}
void draw_grenade_warning(ui::RenderQueue& queue, const Projection& projection,
                          const GrenadeWarningRecord& record, float distance,
                          const GrenadeWarningLiveFrame& frame) {
    warning(queue, projection, record, distance, LiveWarningView{frame});
}
void draw_grenade_warnings(ui::RenderQueue& queue, const GrenadeEspConfig& config,
                           const Projection& projection, std::span<GrenadeWarningRecord> records,
                           std::span<const GrenadeWarningEntity> entities,
                           const GrenadeWarningFrame& frame, GrenadeWarningTexture explosive,
                           GrenadeWarningTexture fire) {
    if (!config.proximity_warning.value || !frame.local_present || frame.life_state != 0)
        return;
    if (frame.movement_type == 10 && (frame.observer_mode == 4 || frame.observer_mode == 5))
        return;
    for (std::size_t i = 0; i < records.size(); ++i) {
        auto& record = records[i];
        if (record.handle == 0xffffffffu || i >= entities.size() || !entities[i].present ||
            entities[i].effects_bit5) {
            record.handle = 0xffffffffu;
            continue;
        }
        const auto& entity = entities[i];
        if ((record.type <= 1 && entity.explosion_effect_tick != 0) || record.suppressed)
            continue;
        auto distance =
            separation(record.type == 2 ? entity.origin : record.position, frame.local_position);
        if (record.type == 2)
            for (const auto& cell : entity.fire_cells) {
                const auto next = separation(cell, frame.local_position);
                distance = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(next), _mm_set_ss(distance)));
            }
        draw_grenade_warning(queue, projection, record, distance, frame,
                             record.kind == GrenadeKind::explosive ? explosive : fire);
    }
}
} // namespace skeet::esp
