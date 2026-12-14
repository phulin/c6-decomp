#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b9c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9d0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace xp2::GameCore::Definition
