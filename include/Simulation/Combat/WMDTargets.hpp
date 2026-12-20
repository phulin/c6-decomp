#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "XP2/Types.hpp"

namespace Simulation::Combat {

struct WMDTargets {
    const GameCore::Map::Instance& map;
    GameCore::PlayerTypes owner;
    GameCore::WMDTypes weapon;
    PlotCoord source;
    int range, radius;

    bool Allowed(PlotCoord) const;
    bool Collect(std::vector<unsigned>&) const;
};

} // namespace Simulation::Combat
