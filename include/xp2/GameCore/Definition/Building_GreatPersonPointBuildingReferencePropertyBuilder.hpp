#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Building_GreatPersonPointBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22875d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287600
    static void AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::Building * buildingReference);
};

} // namespace xp2::GameCore::Definition
