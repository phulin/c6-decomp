#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b300
    static const char * GetPropertySql();
    // XP2 declaration 0x229b310
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace xp2::GameCore::Definition
