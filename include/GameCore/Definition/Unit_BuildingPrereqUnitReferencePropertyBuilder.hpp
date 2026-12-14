#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Unit_BuildingPrereqUnitReferencePropertyBuilder : public ScalerPropertyBuilder<Unit_BuildingPrereqUnitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
