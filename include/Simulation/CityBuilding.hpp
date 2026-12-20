#pragma once

#include <cstdint>

namespace Simulation {

struct CityBuilding {
    std::int16_t location = -1;
    std::int16_t era_created = -1;
    bool pillaged = false;
    std::int16_t units_supported = -1;
};

} // namespace Simulation
