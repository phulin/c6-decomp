#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventPillagedImprovementCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventPillagedImprovementCollectionPropertyBuilder, RandomEvent_PillagedImprovementReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection);
};

} // namespace GameCore::Definition
