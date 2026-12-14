#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include <vector>

namespace GameCore::AI::Operation {

class TeamDefinition {
public:
    // XP2 declaration 0x21592b0
    ~TeamDefinition();
    // XP2 declaration 0x215ce90
    TeamDefinition();
    // XP2 declaration 0x2168ba0
    TeamDefinition(GameCore::AI::Operation::TeamDefinition &&);
    // XP2 declaration 0x2169260
    TeamDefinition(const GameCore::AI::Operation::TeamDefinition &);
private:
    int MinUnits;  // 0x0
    int MaxUnits;  // 0x4
    float StrengthAdvantage;  // 0x8
    float OngoingStrengthAdvantage;  // 0xc
    bool SafeRallyPoint;  // 0x10
    unsigned int ConditionHash;  // 0x14
    std::vector<GameCore::AI::Operation::TeamRequirement> Requirements;  // 0x18
};

} // namespace GameCore::AI::Operation
