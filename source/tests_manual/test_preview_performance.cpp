#include "skeet/menu/preview_layout.hpp"
#include "skeet/esp/fire_footprint.hpp"
#include "skeet/rage/hit_priority.hpp"
#include <cassert>
#include <cstdio>
#include <numbers>
#include <random>

using namespace skeet;
static void check_preview() {
    using namespace ui;
    const auto ct = "models/player/custom_player/legacy/ctm_sas.mdl";
    const auto t = "models/player/custom_player/legacy/tm_phoenix.mdl";
    const auto idle = "ACT_CSGO_UIPLAYER_IDLE";
    const auto scout = "ct_loadout_rifle_ssg08_idle";
    const auto rifle = "t_loadout_rifle02_idle";
    assert(preview_idle_priority(scout, idle, true, ct) >
           preview_idle_priority("idle_awp", idle, true, ct));
    assert(preview_idle_priority(rifle, idle, true, t) >
           preview_idle_priority("t_loadout_rifle02_idle_awp", idle, true, t));
    assert(preview_idle_priority(scout, idle, true, t) < 0);
    assert(preview_idle_priority(rifle, idle, true, ct) < 0);
    assert(preview_idle_priority("ct_loadout_rifle_ssg08_walkup", idle, true, ct) < 0);
    assert(preview_idle_priority("idle", "", false, t) >= 0);
    esp::OccludedModelColorGroup model{};
    model.enabled.value = model.behind_wall.value = 1;
    for (unsigned profile : {0xf0123321u, 0xa0fe14b1u, 0xf0123321u}) {
        model.primary_color.value = profile;
        model.behind_wall_color.value = profile ^ 0x00ffffffu;
        assert(preview_tint(model, true) == profile);
        assert(preview_tint(model, false) == (profile ^ 0x00ffffffu));
    }
    model.enabled.value = 0;
    assert(preview_tint(model, true) == 0xffffffffu);
    for (int scale : {75, 100, 125, 150, 200}) {
        Rectangle panel{180, 78, 226 * scale / 100, 308 * scale / 100};
        Rectangle button{190, 90, 80, 22 * scale / 100};
        const auto area = preview_layout(panel, button, 18, 55, 26, 54, 18, 11 * scale / 100);
        for (int i = 0; i < 360; ++i) {
            double a = i * std::numbers::pi / 180.;
            auto b = area.fit({int(160 + 120 * std::sin(a)), int(110 + 220 * std::cos(a)),
                               int(140 + 110 * std::cos(a)), 260});
            assert(b.x - 18 >= panel.x && b.x + b.width + 3 + 55 <= panel.x + panel.width);
            assert(b.y - 26 > button.y + button.height && b.y + b.height + 54 <= area.flags_bottom);
            assert(area.side_y(b.y) >= area.flags_top);
            assert(area.side_y(b.y) + 18 * area.line_height <= area.flags_bottom);
        }
    }
}

static void check_fire() {
    using namespace esp;
    using namespace esp::world_detail;
    std::vector<Vector3> triangles, outline;
    std::vector<GrowingFire> cells;
    auto area = [&] {
        build_fire_footprint(cells, triangles, outline);
        assert(triangles.size() % 3 == 0 && outline.size() % 2 == 0);
        double value = 0;
        for (unsigned i = 0; i < triangles.size(); i += 3) {
            auto a = triangles[i], b = triangles[i + 1], c = triangles[i + 2];
            value += .5 * std::abs((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x));
        }
        for (auto v : outline)
            assert(std::isfinite(v.x + v.y) && v.z == 12);
        return value;
    };
    cells.push_back({{0, 0, 10}, 60});
    const double circle = std::numbers::pi * 3600;
    const auto one = area();
    assert(std::abs(one - circle) < circle * .01);
    cells.push_back(cells.front());
    assert(area() == one);
    cells.back().position.x = 60;
    const double union_area = 2 * circle - 3600 * (2 * std::acos(.5) - std::sqrt(.75));
    assert(std::abs(area() - union_area) < union_area * .01);
    cells.clear();
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x)
            cells.push_back({{x * 35.f, y * 35.f, 10}, 60});
    const auto total = area();
    assert(total > 120000 && total < 135000 && triangles.size() / 3 < total / 49);
    std::printf("64 cells: %zu triangles, %.0f square units\n", triangles.size() / 3, total);
    cells.push_back({{2000, 0, 10}, 60});
    assert(area() == 0 && outline.empty());
    cells.clear();
    assert(area() == 0 && outline.empty());
}
static void check_points() {
    using namespace rage;
    std::mt19937 rng(9471);
    int skipped = 0;
    for (int trial = 0; trial < 10000; ++trial) {
        std::vector<TargetPoint> all, kept;
        PerfectPoints best;
        const int damage = trial % 2 ? 100 : 63;
        for (int i = 0; i < 48; ++i) {
            TargetPoint p{};
            p.position[0] = float(rng() % 12);
            p.flags = rng() % 4;
            p.damage = (rng() % 3) ? 120 : 70;
            p.chance = (rng() % 2) ? 1.f : .75f;
            p.hitbox = (rng() % 12) ? 1 : -1;
            p.descriptor_weight = float(i);
            if (p.damage < damage) continue;
            all.push_back(p);
            if (best.full_for(p.flags)) {
                ++skipped;
                continue;
            }
            best.observe(p);
            kept.push_back(p);
        }
        TargetCandidate a{}, b{};
        select_hit_points(a, all, .6f);
        select_hit_points(b, kept, .6f);
        assert(a.flags == b.flags && a.primary.descriptor_weight == b.primary.descriptor_weight);
        assert(a.alternate_first.descriptor_weight == b.alternate_first.descriptor_weight);
        assert(a.alternate_second.descriptor_weight == b.alternate_second.descriptor_weight);
    }
    assert(skipped > 0);
    std::printf("10000 synthetic scans: %d / 480000 redundant descriptors skipped\n", skipped);
}
int main() {
    check_preview();
    check_fire();
    check_points();
}
