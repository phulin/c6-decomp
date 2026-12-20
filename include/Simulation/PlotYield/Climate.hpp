#pragma once

#include "Simulation/PlotYield/Types.hpp"
#include <optional>
#include <vector>

namespace Simulation::PlotYield {

struct Drought {
    Index type;
    bool active;
    std::vector<Index> plots;
};

struct Climate {
    std::vector<std::optional<Drought>> droughts{}; // Resolved ID order.
    [[nodiscard]] Index GetActiveDroughtTypeAtPlot(Index plot) const;
};

} // namespace Simulation::PlotYield
