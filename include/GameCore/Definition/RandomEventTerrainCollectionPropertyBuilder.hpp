#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventTerrainCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventTerrainCollectionPropertyBuilder, RandomEvent_TerrainReferenceCollection> {
public:
    // XP2 declaration 0x229d2a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229d330
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection);
};

} // namespace GameCore::Definition
