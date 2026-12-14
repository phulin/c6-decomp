#pragma once

#include <cstdint>

namespace Simulation::Initialization { struct UnitType; }

namespace Simulation::Movement {

// The movement column uses the same terrain index as the plot yield rows.
struct TerrainDefinition {
    std::int32_t movement_cost;
    [[nodiscard]] std::int32_t GetMovementCost() const;
};

[[nodiscard]] std::int32_t GetBaseMoves(const Initialization::UnitType&);
[[nodiscard]] std::int32_t GetBuildCharges(const Initialization::UnitType&);

} // namespace Simulation::Movement
