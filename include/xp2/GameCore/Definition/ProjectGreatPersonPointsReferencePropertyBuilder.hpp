#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>">> {
public:
    // XP2 declaration 0x229af80
    static const char * GetPropertySql();
    // XP2 declaration 0x229b010
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

} // namespace xp2::GameCore::Definition
