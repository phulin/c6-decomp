#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Building_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287ac0
    static void AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace xp2::GameCore::Definition
