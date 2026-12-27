#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Operation {

struct TeamRequirement {
    int UnitTagHash;
    int UnitRequirementHash;
    int MinUnits;
    int MaxUnits;
    float MinPercentage;
    float MaxPercentage;
    bool ReconsiderUntilReady;
    // XP2 declaration 0x2169d00
    TeamRequirement();
};

} // namespace GameCore::AI::Operation
