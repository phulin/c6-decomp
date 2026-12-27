#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent; }
namespace GameCore::Definition { class RandomEvent_PillagedImprovement; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovementReferenceCollection.hpp"

namespace GameCore::Definition {

class RandomEventPillagedImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement> > {
public:
    // XP2 declaration 0x229cf20
    static const char * GetPropertySql();
    // XP2 declaration 0x229cfb0
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection);
};

} // namespace GameCore::Definition
