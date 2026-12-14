#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualGreatWorkCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>">> {
public:
    // XP2 declaration 0x22960a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296130
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection);
};

} // namespace GameCore::Definition
