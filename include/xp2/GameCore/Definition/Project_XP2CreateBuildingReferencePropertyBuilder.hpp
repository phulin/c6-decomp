#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_XP2CreateBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229bd90
    static const char * GetPropertySql();
    // XP2 declaration 0x229bda0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * createBuildingReference);
};

} // namespace xp2::GameCore::Definition
