#pragma once

#include "Simulation/PlotYield/Types.hpp"
#include <limits>
#include <vector>

namespace Simulation::PlotYield {

struct TimelineEntry {
    Index person_class = -1, player = -1;
    Index individual = -1, era = -1;
    Index cost = std::numeric_limits<Index>::max();
    Index turn = -1;

    [[nodiscard]] bool IsValid() const;
};

struct GreatPeople {
    std::vector<TimelineEntry> timeline{};
    [[nodiscard]] Index CountPeopleReceivedByPlayer(Index person_class, Index player) const;
};

} // namespace Simulation::PlotYield
