#pragma once

#include "Simulation/Religion/Types.hpp"

#include <cstdint>
#include <span>

namespace Simulation {

struct WorshipYields {
    std::int32_t founder, building;
    std::span<const WorshipModifier> modifiers{};

    [[nodiscard]] std::int32_t GetReligiousBuildingYieldMultiplier(
        std::int32_t yield, bool domestic) const;
};

} // namespace Simulation
