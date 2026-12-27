#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatPersonIndividual; }
namespace GameCore::Definition { class GreatWork; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GreatWorkReferenceCollection.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualGreatWorkCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork> > {
public:
    // XP2 declaration 0x22960a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296130
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection);
};

} // namespace GameCore::Definition
