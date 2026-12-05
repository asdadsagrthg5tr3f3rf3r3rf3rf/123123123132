#include "skeet/esp/grenade_prediction.hpp"
#include "skeet/render/backend.hpp"
#include "detail.hpp"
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
    constexpr float radius = 32.f;
    const auto saved_depth = queue.get_depth();
    queue.set_depth(0.5f);
    constexpr std::uint32_t bloom[]{0x066e6e6eu, 0x0d6b6b6bu, 0x1b636363u, 0x315b5b5bu,
                                    0x50535353u};
    for (std::size_t i = 0; i < std::size(bloom); ++i) {
        const auto halo_radius = radius + 8.f - float(i) * 1.5f;
        queue.circle({point.x, point.y, shade(bloom[i], opacity), halo_radius, 0.f, 1.f});
    }
    queue.circle({point.x, point.y, shade(0xff242424u, opacity), radius, 0.f, 1.f});
    queue.circle_outline({point.x, point.y, shade(0xff545454u, opacity), radius, 0.f, 1.f, 1.35f});

    const auto texture = view.texture(record.kind);
    const auto ink = shade(0xf2ffffffu, opacity);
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
    const auto tenths = std::int32_t(clamp(record.end_time - view.now(), 0.f, 60.f) * 10.f + 0.5f);
    const auto label =
        record.kind == GrenadeKind::explosive
            ? detail::decimal(truncate(clamp(record.damage, 0.f, 999.f)))
            : detail::decimal(tenths / 10) + u"." + detail::decimal(tenths % 10) + u"s";
    queue.text(point.x, point.y + 16, ink, 0x18 | ui::grenade_badge_font_flag, 0, label);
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
