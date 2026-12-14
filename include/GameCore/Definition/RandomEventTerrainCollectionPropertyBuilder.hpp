#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomEventTerrainCollectionPropertyBuilder : public CollectionPropertyBuilder<RandomEventTerrainCollectionPropertyBuilder, RandomEvent_TerrainReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection);
};

} // namespace GameCore::Definition
