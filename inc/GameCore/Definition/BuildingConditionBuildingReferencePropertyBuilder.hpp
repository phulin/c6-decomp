#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class BuildingCondition; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingConditionBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287410
    static const char * GetPropertySql();
    // XP2 declaration 0x2287450
    static void AssignProperty(GameCore::Definition::BuildingCondition * buildingCondition, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
