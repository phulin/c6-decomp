#pragma once

#include "Simulation/PlotYield/Types.hpp"
#include <optional>

namespace Simulation { struct DistrictWork; }

namespace Simulation::PlotYield {

struct DistrictState {
    Index type;
    bool complete = false, pillaged = false, defensible = false;
    std::optional<Index> owner{}; // Defaults to the plot owner for colocated district views.
    const DistrictWork* instance = nullptr; // Stable placed district, when managed by construction.
};

} // namespace Simulation::PlotYield
