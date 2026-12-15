#pragma once

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Formation/Instance.hpp"

namespace Simulation::UnitModifierValue {

int Cost(const GameCore::AI::GameModifierAnalysis& analysis, int type);

int Cost(const GameCore::AI::GameModifierAnalysis& analysis);

} // namespace Simulation::UnitModifierValue
