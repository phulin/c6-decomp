#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class CivicPrereq; }

#include "GameCore/Definition/CivicPrereqReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class CivicPrereqCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPrereqCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq> > {
public:
    // XP2 declaration 0x2288ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288f50
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection);
};

} // namespace GameCore::Definition
