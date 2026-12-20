#pragma once

#include "Simulation/PlotYield/Types.hpp"
#include <map>
#include <vector>

namespace Simulation::PlotYield {

struct FeatureManager {
    std::vector<Index> fallback{};
    std::map<Index, std::vector<Index>> changes{};
    [[nodiscard]] Index GetPlotYield(Index plot, Index yield) const;
};

} // namespace Simulation::PlotYield
