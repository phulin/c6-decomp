#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/BoostReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class TechnologyBoostCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyBoostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> > {
public:
    // XP2 declaration 0x2321ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321ee0
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
};

} // namespace GameCore::Definition
