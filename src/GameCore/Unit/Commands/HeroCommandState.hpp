#pragma once

#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/HeroesManager.hpp"

namespace GameCore::Unit::Commands {
template<class Handler>
bool HeroBaseHandler::targets(const Handler& handler, const Actor& actor, const Command& command,
                              bool preview, Values* results, int range) const {
    const auto* map = units().game.map;
    if (!map) return false;
    const auto origin = actor.unit.GetLocation();
    const auto requested = target(command);
    if (requested.IsValid()) {
        const auto* plot = map->GetPlot(requested);
        if (plot && handler.PlotHasValidTarget(actor, *plot) &&
            map->GetPlotDistance(origin, requested) <= range) return true;
    } else if (range >= 0) {
        std::vector<int> plots;
        map->IterateNeighbors(origin.x, origin.y, range, [&](const auto* plot) {
            if (handler.PlotHasValidTarget(actor, *plot)) plots.push_back(plot->index);
        });
        if (!plots.empty()) {
            if (results) results->arrays[0x7341ab55] = std::move(plots);
            return true;
        }
    }
    failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
    return preview;
}
} // namespace GameCore::Unit::Commands
