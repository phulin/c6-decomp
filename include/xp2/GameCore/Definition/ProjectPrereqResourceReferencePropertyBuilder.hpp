#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectPrereqResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b390
    static const char * GetPropertySql();
    // XP2 declaration 0x229b3a0
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Resource * prereqResourceReference);
};

} // namespace xp2::GameCore::Definition
