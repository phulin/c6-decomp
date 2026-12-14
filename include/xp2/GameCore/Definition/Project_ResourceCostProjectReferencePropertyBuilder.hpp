#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_ResourceCostProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b960
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9a0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Project * projectReference);
};

} // namespace xp2::GameCore::Definition
