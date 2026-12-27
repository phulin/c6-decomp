#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class StartingBuilding; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBuildingBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23211b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23211c0
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
