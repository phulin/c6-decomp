#pragma once
#include "GameCore/AI/Operation/TeamRequirement.hpp"
namespace GameCore::AI::Operation {
inline TeamRequirement::TeamRequirement() {
    UnitTagHash = UnitRequirementHash = MinUnits = MaxUnits = -1;
    MinPercentage = 0;
    MaxPercentage = 1;
    ReconsiderUntilReady = false;
}
}
