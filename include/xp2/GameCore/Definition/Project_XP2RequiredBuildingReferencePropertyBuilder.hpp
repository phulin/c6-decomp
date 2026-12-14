#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_XP2RequiredBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229bdf0
    static const char * GetPropertySql();
    // XP2 declaration 0x229be00
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * requiredBuildingReference);
};

} // namespace xp2::GameCore::Definition
