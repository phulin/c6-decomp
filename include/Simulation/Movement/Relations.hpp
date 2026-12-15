#pragma once

#include <cstdint>
#include <vector>

namespace Simulation::Movement {

// XP2 stores these as three parallel reverse-triangular relation arrays.
struct Relations {
    std::int32_t player_count = 0;
    std::vector<std::int32_t> war_types{}, alliance_types{};
    std::vector<bool> permanent{};

    [[nodiscard]] bool IsAtWar(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool IsAllied(std::int32_t a, std::int32_t b) const;
    [[nodiscard]] bool IsPermanentlyAllied(std::int32_t a, std::int32_t b) const;
};

} // namespace Simulation::Movement
