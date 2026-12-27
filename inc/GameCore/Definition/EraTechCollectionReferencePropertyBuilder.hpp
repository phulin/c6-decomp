#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/TechnologyReferenceCollection.hpp"

namespace GameCore::Definition {

class EraTechCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraTechCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> > {
public:
    // XP2 declaration 0x22924d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292510
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::TechnologyReferenceCollection && techCollectionReference);
};

} // namespace GameCore::Definition
