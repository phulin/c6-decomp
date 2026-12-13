#pragma once

#include <array>
#include <cstdint>

namespace c6::plot_views {

struct RiverInfo {
    // East, southeast, southwest, west, northwest, northeast.
    std::array<std::int8_t, 6> flow{-1, -1, -1, -1, -1, -1};
    std::int8_t count = 0, crossings = 0;
    std::array<bool, 6> edges{};
};

} // namespace c6::plot_views
