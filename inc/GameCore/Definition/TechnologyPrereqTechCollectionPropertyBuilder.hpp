#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class TechnologyPrereq; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/TechnologyPrereqReferenceCollection.hpp"

namespace GameCore::Definition {

class TechnologyPrereqTechCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> > {
public:
    // XP2 declaration 0x23223a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322430
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection);
};

} // namespace GameCore::Definition
