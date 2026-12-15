#pragma once

#include <cstdint>
#include <vector>

namespace Simulation {

struct BuildingStats {
    std::vector<std::int32_t> counts;  // Game-wide, in definition order.
    std::int32_t fallback = 0;

    void OnBuildingConstructed(std::int32_t index, std::int32_t plot, bool constructed);
    [[nodiscard]] std::int32_t GetNumBuildings(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetNumBuildingsBuilt(std::int32_t index) const;
};

} // namespace Simulation
