#pragma once

#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Types/Vector.hpp"
#include "GameCore/Map/Instance.hpp"

namespace Simulation::PlotRequirements {

bool IsShallowWater(const GameCore::Map::Plot::Instance& plot);

template<class Visitor>
void VisitAdjacent(const GameCore::Map::Plot::Instance* plot, Visitor visit) {
    if (!plot) return;
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;
    map->grid.IterateRing(&plot->plot, 1, [&](const auto* neighbor) {
        visit(map->BorrowPlot(neighbor->index));
    });
}

} // namespace Simulation::PlotRequirements
