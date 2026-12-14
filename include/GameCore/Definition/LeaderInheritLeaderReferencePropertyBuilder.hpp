#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class LeaderInheritLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22993d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22993e0
    static void AssignProperty(GameCore::Definition::Leader * leader, const GameCore::Definition::Leader * inheritLeaderReference);
};

} // namespace GameCore::Definition
