#pragma once

#include "Simulation/PlotYield/Types.hpp"
#include <span>

namespace GameCore::Map::Improvement { struct Yields; }
namespace Simulation { struct WorkerPlot; }

namespace Simulation::PlotYield {

// Borrow both inputs for as long as WorkerInputs::yield_rules is bound.
struct WorkerQuery {
    const GameCore::Map::Improvement::Yields& rules;
    std::span<const WorkerPlot> plots;
    [[nodiscard]] Index operator()(Index plot, Index yield, Index player) const;
};

} // namespace Simulation::PlotYield
