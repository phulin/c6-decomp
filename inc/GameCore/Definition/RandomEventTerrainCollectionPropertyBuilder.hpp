#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent; }
namespace GameCore::Definition { class RandomEvent_Terrain; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/RandomEvent_TerrainReferenceCollection.hpp"

namespace GameCore::Definition {

class RandomEventTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain> > {
public:
    // XP2 declaration 0x229d2a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229d330
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection);
};

} // namespace GameCore::Definition
