#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI { class GameModifierAnalysis; }

namespace Simulation::YieldAnalysis {

bool AddUnitProduction(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint multiplier);

} // namespace Simulation::YieldAnalysis
