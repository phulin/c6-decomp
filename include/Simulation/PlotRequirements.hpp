#pragma once

#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Types/Vector.hpp"
#include "GameCore/Map/Instance.hpp"

namespace Simulation::PlotRequirements {

inline bool IsShallowWater(const GameCore::Map::Plot::Instance& plot) {
    const auto& tile = plot.tile();
    const auto& defs = plot.terrain.world.build.yields.defs;
    const auto type = static_cast<unsigned>(tile.GetTerrainType());
    Movement::Plot view{};
    view.water = tile.IsWater(defs);
    if (type < defs.terrains.size()) view.terrain_shallow = defs.terrains[type].IsShallowWater();
    return view.IsShallowWater();
}

template<class Predicate>
bool Adjacent(const GameCore::Map::Plot::Instance* plot, Predicate match) {
    if (!plot) return false;
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;
    bool matched = false;
    map->grid.IterateRing(&plot->plot, 1, [&](const auto* neighbor) {
        if (match(*map->BorrowPlot(neighbor->index))) matched = true;
    });
    return matched;
}

// XP2 considers only the first proposal for each neighbor. A different
// proposed type never conceals the live district, improvement or wonder.
template<class Predicate>
bool Adjacent(const GameCore::Map::Plot::Instance* plot, const GameCore::AI::AiMapChanges& changes,
              Predicate match) {
    return Adjacent(plot, [&](const auto& neighbor) {
        for (const auto& change : changes)
            if (change.PlotIndex == neighbor.plot.index) return match(neighbor, &change);
        return match(neighbor, nullptr);
    });
}

} // namespace Simulation::PlotRequirements
