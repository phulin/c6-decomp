#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectVisualBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b420
    static const char * GetPropertySql();
    // XP2 declaration 0x229b430
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * visualBuildingReference);
};

} // namespace GameCore::Definition
