#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Terrain_YieldChange; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Terrain_YieldChangeReferenceCollection.hpp"

namespace GameCore::Definition {

class YieldTerrainChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> > {
public:
    // XP2 declaration 0x23258a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325930
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
};

} // namespace GameCore::Definition
