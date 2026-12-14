#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectPrereqProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b820
    static const char * GetPropertySql();
    // XP2 declaration 0x229b830
    static void AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * projectReference);
};

} // namespace xp2::GameCore::Definition
