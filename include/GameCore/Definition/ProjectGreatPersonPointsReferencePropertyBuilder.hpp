#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectGreatPersonPointsReferencePropertyBuilder : public CollectionPropertyBuilder<ProjectGreatPersonPointsReferencePropertyBuilder, Project_GreatPersonPointReferenceCollection> {
public:
    // XP2 declaration 0x229af80
    static const char * GetPropertySql();
    // XP2 declaration 0x229b010
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

} // namespace GameCore::Definition
