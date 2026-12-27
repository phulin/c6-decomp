#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Government; }
namespace GameCore::Definition { class StartingGovernment; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/StartingGovernmentReferenceCollection.hpp"

namespace GameCore::Definition {

class GovernmentStartingGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> > {
public:
    // XP2 declaration 0x2294da0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294db0
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};

} // namespace GameCore::Definition
