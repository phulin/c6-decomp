#pragma once

#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Types/Vector.hpp"
#include "GameCore/Map/Instance.hpp"

namespace Simulation::PlotRequirements {

bool IsShallowWater(const GameCore::Map::Plot::Instance& plot);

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
