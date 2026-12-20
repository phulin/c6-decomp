#pragma once

#include "Serialization/SavedText.hpp"

#include <cstdint>

namespace Simulation {

struct BuildingName {
    std::int32_t building = -1;
    SavedText text{};
};

} // namespace Simulation
