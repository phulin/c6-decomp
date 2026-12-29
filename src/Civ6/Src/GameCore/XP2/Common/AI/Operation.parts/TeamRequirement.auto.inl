#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
namespace GameCore::AI::Operation {
inline TeamRequirement::TeamRequirement() {
    UnitTagHash = UnitRequirementHash = MinUnits = MaxUnits = -1;
    MinPercentage = 0;
    MaxPercentage = 1;
    ReconsiderUntilReady = false;
}
}
