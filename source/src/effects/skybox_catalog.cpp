#include "skeet/effects/skybox_catalog.hpp"
#include <algorithm>
#include <filesystem>

namespace skeet::effects {
namespace {
Skybox make_sky(std::u16string label, std::string material) {
    std::uint32_t id = 2166136261u;
    for (unsigned char c : material)
        id = (id ^ c) * 16777619u;
    return {std::move(label), std::move(material), id};
}
std::vector<Skybox> collect() {
    std::vector<Skybox> result{
        make_sky(u"Tibet", "cs_tibet"),
        make_sky(u"Baggage", "cs_baggage_skybox_"),
        make_sky(u"Monastery", "embassy"),
        make_sky(u"Italy", "italy"),
        make_sky(u"Aztec", "jungle"),
        make_sky(u"Vertigo", "office"),
        make_sky(u"Daylight", "sky_cs15_daylight01_hdr"),
        make_sky(u"Daylight (2)", "vertigoblue_hdr"),
        make_sky(u"Clouds", "sky_cs15_daylight02_hdr"),
        make_sky(u"Clouds (2)", "vertigo"),
        make_sky(u"Gray", "sky_day02_05_hdr"),
        make_sky(u"Clear", "nukeblank"),
        make_sky(u"Canals", "sky_venice"),
        make_sky(u"Cobblestone", "sky_cs15_daylight03_hdr"),
        make_sky(u"Assault", "sky_cs15_daylight04_hdr"),
        make_sky(u"Clouds (Dark)", "sky_csgo_cloudy01"),
        make_sky(u"Night", "sky_csgo_night02"),
        make_sky(u"Night (2)", "sky_csgo_night02b"),
        make_sky(u"Night (Flat)", "sky_csgo_night_flat"),
        make_sky(u"Dusty", "sky_dust"),
        make_sky(u"Rainy", "vietnam"),
    };
    namespace fs = std::filesystem;
    std::error_code ec;
    for (fs::directory_iterator it("csgo/materials/skybox", ec), end; !ec && it != end;
         it.increment(ec)) {
        if (!it->is_regular_file(ec))
            continue;
        auto filename = it->path().filename().u8string();
        std::string name(filename.begin(), filename.end());
        if (!name.ends_with("dn.vtf") || name.size() == 6)
            continue;
        name.resize(name.size() - 6);
        if (std::any_of(result.begin(), result.end(),
                        [&](const Skybox& sky) { return sky.material == name; }))
            continue;
        auto label = it->path().filename().u16string();
        label.resize(label.size() - 6);
        std::replace(label.begin(), label.end(), u'_', u' ');
        result.push_back(make_sky(u"Custom: " + label, std::move(name)));
    }
    std::sort(result.begin(), result.end(),
              [](const Skybox& a, const Skybox& b) { return a.label < b.label; });
    return result;
}
}
const std::vector<Skybox>& skyboxes() {
    static const auto list = collect();
    return list;
}
const Skybox* find_skybox(std::int32_t id) {
    const auto& list = skyboxes();
    auto it = std::find_if(list.begin(), list.end(), [id](const Skybox& sky) {
        return sky.id == static_cast<std::uint32_t>(id);
    });
    return it == list.end() ? nullptr : &*it;
}
}
