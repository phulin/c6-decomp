#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectVisualBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b420
    static const char * GetPropertySql();
    // XP2 declaration 0x229b430
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * visualBuildingReference);
};

} // namespace xp2::GameCore::Definition
