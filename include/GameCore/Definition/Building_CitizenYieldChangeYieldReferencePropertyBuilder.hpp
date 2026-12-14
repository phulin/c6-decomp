#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_CitizenYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287580
    static const char * GetPropertySql();
    // XP2 declaration 0x22875b0
    static void AssignProperty(GameCore::Definition::Building_CitizenYieldChange * building_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
