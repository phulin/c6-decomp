#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectRequiredBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b3f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b400
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * requiredBuildingReference);
};

} // namespace GameCore::Definition
