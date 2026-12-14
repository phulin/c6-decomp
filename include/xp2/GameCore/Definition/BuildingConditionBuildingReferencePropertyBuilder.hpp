#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingConditionBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287410
    static const char * GetPropertySql();
    // XP2 declaration 0x2287450
    static void AssignProperty(GameCore::Definition::BuildingCondition * buildingCondition, const GameCore::Definition::Building * buildingReference);
};

} // namespace xp2::GameCore::Definition
