#pragma once
#include "GameCore/AI/GreatWorkComboInfo.hpp"
namespace GameCore::AI {
inline GreatWorkComboInfo::GreatWorkComboInfo()
    : Index(-1), Building(-1), OriginalSlot(-1), ThemedByCreator(true), ThemedByEra(true),
      DuplicateCreators(0), DuplicateEras(0), BaseYieldScore(0), BaseTourismScore(0),
      WorkingScore(0), AssignedScore(0), GoalBuilding(-1) {}
}
