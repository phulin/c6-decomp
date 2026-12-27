#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Operation { struct TeamRequirement; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::Operation {

struct TeamDefinition {
    int MinUnits;
    int MaxUnits;
    float StrengthAdvantage;
    float OngoingStrengthAdvantage;
    bool SafeRallyPoint;
    uint ConditionHash;
    ::Types::Vector<GameCore::AI::Operation::TeamRequirement, ::Types::LinearAlloc::Default<1, 0> > Requirements;
    // XP2 declaration 0x215ce90
    TeamDefinition();
};

} // namespace GameCore::AI::Operation
