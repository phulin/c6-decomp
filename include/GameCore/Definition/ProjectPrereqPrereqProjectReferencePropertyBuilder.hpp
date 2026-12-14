#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqPrereqProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b7d0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b800
    static void AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * prereqProjectReference);
};

} // namespace GameCore::Definition
