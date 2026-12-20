#pragma once

#include "XP2/Types.hpp"

namespace Simulation::AICities {

bool AddDistrictAmenity(GameCore::AI::GameModifierAnalysis& analysis);
void AddTourism(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint amount);

} // namespace Simulation::AICities
