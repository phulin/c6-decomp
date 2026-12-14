#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_BuildingCostProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b8b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b8c0
    static void AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Project * projectReference);
};

} // namespace xp2::GameCore::Definition
