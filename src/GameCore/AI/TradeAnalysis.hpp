#pragma once

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Trade/Manager.hpp"

namespace Simulation::TradeAnalysis {

const GameCore::Trade::Manager* Routes(const GameCore::AI::GameModifierAnalysis& analysis);
void AddResourceYield(GameCore::AI::GameModifierAnalysis& analysis, const GameCore::Trade::Manager& routes,
                      const GameCore::Trade::Route& route, unsigned resourceClass, GameCore::YieldTypes yield, int amount);

} // namespace Simulation::TradeAnalysis
