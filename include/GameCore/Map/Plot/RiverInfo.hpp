#pragma once

#include <array>
#include <cstdint>

namespace GameCore::Map::Reflection {

struct RiverInfo1 {
    // East, southeast, southwest, west, northwest, northeast.
    std::array<std::int8_t, 6> flow{-1, -1, -1, -1, -1, -1};
    std::int8_t count = 0, crossings = 0;
    std::array<bool, 6> edges{};
};

} // namespace GameCore::Map::Reflection

namespace Simulation::PlotViews {
using RiverInfo = GameCore::Map::Reflection::RiverInfo1;
}
