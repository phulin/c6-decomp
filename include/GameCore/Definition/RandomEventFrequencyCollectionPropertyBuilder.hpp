#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventFrequencyCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventFrequencyCollectionPropertyBuilder, RandomEvent_FrequencyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection);
};

} // namespace GameCore::Definition
