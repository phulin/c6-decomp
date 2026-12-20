#pragma once

#include <cstdint>

namespace Simulation {

struct UnitBuildingPrerequisite {
    std::int32_t building = -1; // Missing reference.
    std::int32_t supported = -1;
};

} // namespace Simulation
