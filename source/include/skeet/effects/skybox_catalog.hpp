#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace skeet::effects {
struct Skybox {
    std::u16string label;
    std::string material;
    std::uint32_t id;
};
const std::vector<Skybox>& skyboxes();
const Skybox* find_skybox(std::int32_t id);
}
