#include "skeet/esp/grenade_prediction.hpp"
#include "skeet/esp/warning_timer.hpp"
#include "skeet/render_queue.hpp"
#include <cassert>
#include <cstring>
#include <string>
#include <vector>
using namespace skeet;
namespace skeet::ui {
struct Packet {
    unsigned op;
    std::size_t offset, size;
};
std::vector<Packet> packets;
std::vector<unsigned> icon_colors;
std::vector<std::u16string> labels;
std::uint32_t desaturate_color(std::uint32_t color, bool) noexcept {
    return color;
}
void RenderQueue::set_depth(float value) {
    depth = value;
}
float RenderQueue::get_depth() const noexcept {
    return depth;
}
std::byte* RenderQueue::append(unsigned op, unsigned bytes) {
    auto offset = commands.size();
    packets.push_back({op, offset, bytes});
    commands.resize(offset + bytes);
    return commands.data() + offset;
}
void RenderQueue::text(int, int, unsigned, unsigned, int, std::u16string_view text) {
    labels.emplace_back(text);
}
void RenderQueue::texture(TextureCommand c) {
    icon_colors.push_back(c.color);
}
}
int main() {
    esp::Projection p{};
    p.matrix[15] = 1;
    p.horizontal_scale = 640;
    p.vertical_scale = 360;
    esp::GrenadeWarningFrame frame{};
    frame.local_present = true;
    frame.health = 100;
    frame.width = 1280;
    frame.height = 720;
    frame.tick_interval = 1.f / 64;
    esp::GrenadeWarningRecord record{};
    record.handle = 1;
    record.creation_time = 0;
    record.end_time = 2;
    record.kind = esp::GrenadeKind::explosive;
    record.damage = 75;
    esp::GrenadeWarningTexture image{12, 24, 24};
    ui::RenderQueue q;
    q.depth = .3f;
    for (int tick = 0; tick <= 128; ++tick) {
        ui::packets.clear();
        q.commands.clear();
        frame.tick_count = tick + 1;
        esp::draw_grenade_warning(q, p, record, 100, frame, image);
        assert(q.depth == .3f);
        if (tick == 128) {
            assert(ui::packets.empty());
            continue;
        }
        assert(ui::packets.size() == (tick ? 8u : 7u));
        for (auto packet : ui::packets) {
            unsigned vertices = 0;
            std::memcpy(&vertices, q.commands.data() + packet.offset, 4);
            assert(vertices < 768 && vertices * 12 + 4 == packet.size);
        }
        assert(ui::packets[6].op == 8 && (!tick || ui::packets[7].op == 7));
        const auto count = (ui::packets[6].size - 4) / 12;
        auto at = [&](unsigned i) {
            esp::warning_timer::PointF v{};
            std::memcpy(&v, q.commands.data() + ui::packets[6].offset + 4 + 12 * i, sizeof v);
            return v;
        };
        auto a = at(1), b = at(count / 3 - 3);
        assert(std::abs(a.x + b.x - 1280) < .001f && std::abs(a.y - b.y) < .001f);
        if (tick == 0)
            assert(a.y > 389);
        if (tick == 64)
            assert(std::abs(a.y - 360) < .001f);
        if (tick == 127)
            assert(a.y < 331);
        assert(ui::labels.back() == u"75");
        assert(ui::icon_colors.back() == esp::warning_timer::icon_ink(100, true));
    }
    frame.tick_count = 65;
    record.kind = esp::GrenadeKind::smoke;
    esp::draw_grenade_warning(q, p, record, 50, frame, image);
    assert(ui::labels.back() == u"1.0s" && ui::icon_colors.back() == 0xf2ffffffu);
    record.kind = esp::GrenadeKind::molotov;
    esp::draw_grenade_warning(q, p, record, 50, frame, image);
    assert(ui::icon_colors.back() == esp::warning_timer::icon_ink(50, true));
    auto n = ui::packets.size();
    esp::GrenadeEspConfig config{};
    config.proximity_warning.value = 0;
    esp::GrenadeWarningEntity entity{};
    entity.present = true;
    esp::draw_grenade_warnings(q, config, p, {&record, 1}, {&entity, 1}, frame, image, image);
    esp::draw_grenade_warning(q, p, record, 401, frame, image);
    assert(ui::packets.size() == n);
}
