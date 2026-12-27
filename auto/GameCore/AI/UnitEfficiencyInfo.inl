#pragma once
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
namespace GameCore::AI {
inline UnitEfficiencyInfo::UnitEfficiencyInfo()
    : UnitType(static_cast<UnitTypes>(-1)), IsObsolete(false), NumInUse(0),
      MaintenainceResource(static_cast<ResourceTypes>(-1)), NumResourceNeeded(0) {}
}
