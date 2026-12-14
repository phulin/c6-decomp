#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_ResourceCostResourceReferencePropertyBuilder : public ScalerPropertyBuilder<Building_ResourceCostResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
