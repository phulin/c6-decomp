#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
namespace GameCore::AI {
inline AiMapChange::AiMapChange()
    : PlotIndex(-1),
      AddedWonder(GameCore::BuildingTypes::NO_BUILDING),
      AddedDistrict(GameCore::DistrictTypes::NO_DISTRICT),
      AddedImprovement(GameCore::ImprovementTypes::NO_IMPROVEMENT) {}
}
