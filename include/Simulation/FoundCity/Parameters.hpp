#pragma once

#include "Simulation/FoundCity/Types.hpp"

#include <string>

namespace Simulation::FoundCity {

struct Parameters {
    Id original_owner = -1;
    bool capital = false, original_capital = false;
    Hash transfer = Initialization::none;
    Id founded = -1;
    std::string name{};
};

} // namespace Simulation::FoundCity
