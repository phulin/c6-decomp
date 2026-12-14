#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectPrereqPrereqProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b7d0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b800
    static void AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * prereqProjectReference);
};

} // namespace xp2::GameCore::Definition
