#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventPillagedImprovementCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventPillagedImprovementCollectionPropertyBuilder, RandomEvent_PillagedImprovementReferenceCollection> {
public:
    // XP2 declaration 0x229cf20
    static const char * GetPropertySql();
    // XP2 declaration 0x229cfb0
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection);
};

} // namespace GameCore::Definition
