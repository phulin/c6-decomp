#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b3c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b3d0
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
