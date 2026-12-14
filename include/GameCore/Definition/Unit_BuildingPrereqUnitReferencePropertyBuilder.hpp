#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Unit_BuildingPrereqUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Unit_BuildingPrereqUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23257a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23257b0
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
