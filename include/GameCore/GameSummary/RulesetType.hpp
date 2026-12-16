#pragma once

#include "GameCore/GameSummary/InternedString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::GameSummary {

class RulesetType {
public:
    RulesetType();

    InternedString Type;  // 0x0
    InternedString Kind;  // 0x8
    InternedString Name;  // 0x10
    InternedString Icon;  // 0x18
};

} // namespace GameCore::GameSummary
