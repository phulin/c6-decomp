#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "Simulation/PlotYield/Types.hpp"
#include <vector>

namespace GameCore::Cache::Map::Plot { struct Instance; }

namespace Simulation::PlotYield {

// Preserve the input plot identity for live queries and the native kind
// check for views whose location must be resolved against the current map.
struct PlotInput {
    const GameCore::Map::IInstance::Plot& plot;
    bool (*is_final_kind_of)(Hash);
    PlotInput(const GameCore::Map::IInstance::Plot& live);
    PlotInput(const GameCore::Cache::Map::Plot::Instance& cache);
};

struct MapChange {
    Index plot, district;
    [[nodiscard]] bool MatchesPlot(const GameCore::Map::IInstance::Plot& target) const;
    [[nodiscard]] bool MatchesOtherDistrictPlot(const GameCore::Map::IInstance::Plot&) const;
    [[nodiscard]] bool MatchesSpecificDistrictPlot(const GameCore::Map::IInstance::Plot&) const;
};

struct Contribution {
    Hash id;
    std::vector<Index> tiles;
};

} // namespace Simulation::PlotYield
