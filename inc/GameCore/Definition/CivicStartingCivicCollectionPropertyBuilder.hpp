#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class StartingCivic; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/StartingCivicReferenceCollection.hpp"

namespace GameCore::Definition {

class CivicStartingCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> > {
public:
    // XP2 declaration 0x2289240
    static const char * GetPropertySql();
    // XP2 declaration 0x22892d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};

} // namespace GameCore::Definition
