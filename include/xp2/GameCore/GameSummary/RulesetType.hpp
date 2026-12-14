#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameSummary {

class RulesetType {
public:
    // XP2 declaration 0x2d371f0
    RulesetType();
private:
    xp2::Type<"GameCore::GameSummary::InternedString"> Type;  // 0x0
    xp2::Type<"GameCore::GameSummary::InternedString"> Kind;  // 0x8
    xp2::Type<"GameCore::GameSummary::InternedString"> Name;  // 0x10
    xp2::Type<"GameCore::GameSummary::InternedString"> Icon;  // 0x18
};

} // namespace xp2::GameCore::GameSummary
