#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Unit_BuildingPrereq; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325760
    static const char * GetPropertySql();
    // XP2 declaration 0x2325780
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};

} // namespace GameCore::Definition
