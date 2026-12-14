#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_ResourceCostResourceReferencePropertyBuilder : public ScalerPropertyBuilder<Project_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b9c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9d0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
