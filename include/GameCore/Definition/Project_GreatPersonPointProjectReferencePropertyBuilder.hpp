#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_GreatPersonPointProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b930
    static const char * GetPropertySql();
    // XP2 declaration 0x229b940
    static void AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::Project * projectReference);
};

} // namespace GameCore::Definition
