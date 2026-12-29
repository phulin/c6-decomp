#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
namespace GameCore::AI {
inline UnitEfficiencyInfo::UnitEfficiencyInfo()
    : UnitType(static_cast<UnitTypes>(-1)), IsObsolete(false), NumInUse(0),
      MaintenainceResource(static_cast<ResourceTypes>(-1)), NumResourceNeeded(0) {}
}
