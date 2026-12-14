#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class LeaderInheritLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::LeaderInheritLeaderReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22993d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22993e0
    static void AssignProperty(GameCore::Definition::Leader * leader, const GameCore::Definition::Leader * inheritLeaderReference);
};

} // namespace xp2::GameCore::Definition
