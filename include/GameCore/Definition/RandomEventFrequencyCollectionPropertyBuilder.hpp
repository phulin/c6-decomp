#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventFrequencyCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventFrequencyCollectionPropertyBuilder, RandomEvent_FrequencyReferenceCollection> {
public:
    // XP2 declaration 0x229cb70
    static const char * GetPropertySql();
    // XP2 declaration 0x229cc00
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection);
};

} // namespace GameCore::Definition
