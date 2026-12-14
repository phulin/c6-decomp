#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Operation {

class TeamRequirement {
public:
    // XP2 declaration 0x2169d00
    TeamRequirement();
private:
    int UnitTagHash;  // 0x0
    int UnitRequirementHash;  // 0x4
    int MinUnits;  // 0x8
    int MaxUnits;  // 0xc
    float MinPercentage;  // 0x10
    float MaxPercentage;  // 0x14
    bool ReconsiderUntilReady;  // 0x18
};

} // namespace xp2::GameCore::AI::Operation
