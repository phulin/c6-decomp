#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWork_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22969f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a20
    static void AssignProperty(GameCore::Definition::GreatWork_YieldChange * greatWork_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
