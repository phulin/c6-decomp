#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartingBuildingDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321210
    static const char * GetPropertySql();
    // XP2 declaration 0x2321220
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::District * districtReference);
};

} // namespace xp2::GameCore::Definition
