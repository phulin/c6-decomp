#pragma once

#include <cstdint>
#include <limits>

namespace GameCore::Game::Climate {

inline int ScaleFootprint(std::int64_t total, int modifier) {
    // XP2 multiplies at 64 bits and clamps only positive overflow after scaling.
    const int percent = static_cast<int>(modifier + 100u);
    const auto product = static_cast<std::int64_t>(static_cast<std::uint64_t>(total) * percent);
    const auto footprint = product / 100;
    constexpr int maximum = std::numeric_limits<int>::max();
    return footprint > maximum ? maximum : static_cast<int>(footprint);
}

} // namespace GameCore::Game::Climate
