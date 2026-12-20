#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "Simulation/PlotYield/Types.hpp"
#include <functional>

namespace GameEffects { struct PlotYieldData; }
namespace Simulation::PlotYield { struct CityState; }

namespace Simulation::PlotYield {

struct PlotEffects {
    std::function<Hash(const GameCore::Map::IInstance::Plot&, const CityState*, Index improvement)> add;
    std::function<const GameEffects::PlotYieldData&(Hash)> get;
    std::function<void(Hash)> remove;
};

} // namespace Simulation::PlotYield
