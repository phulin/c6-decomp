#pragma once
#include "GameCore/AI/AiMapChange.hpp"
namespace GameCore::AI {
inline AiMapChange::AiMapChange()
    : PlotIndex(-1),
      AddedWonder(GameCore::BuildingTypes::NO_BUILDING),
      AddedDistrict(GameCore::DistrictTypes::NO_DISTRICT),
      AddedImprovement(GameCore::ImprovementTypes::NO_IMPROVEMENT) {}
}
