#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2325760
    static const char * GetPropertySql();
    // XP2 declaration 0x2325780
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};

} // namespace xp2::GameCore::Definition
