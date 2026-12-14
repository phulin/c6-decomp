#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b330
    static const char * GetPropertySql();
    // XP2 declaration 0x229b340
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace xp2::GameCore::Definition
