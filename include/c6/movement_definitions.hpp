#pragma once

#include <cstdint>

namespace c6::initialization { struct UnitType; }

namespace c6::movement {

// The movement column uses the same terrain index as the plot yield rows.
struct TerrainDefinition {
    std::int32_t movement_cost;
    [[nodiscard]] std::int32_t GetMovementCost() const;
};

[[nodiscard]] std::int32_t GetBaseMoves(const initialization::UnitType&);
[[nodiscard]] std::int32_t GetBuildCharges(const initialization::UnitType&);

} // namespace c6::movement
