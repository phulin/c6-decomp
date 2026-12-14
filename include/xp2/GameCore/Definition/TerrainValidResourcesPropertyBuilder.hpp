#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TerrainValidResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TerrainValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>">> {
public:
    // XP2 declaration 0x2322f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2322fb0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::ResourceReferenceCollection && validResources);
};

} // namespace xp2::GameCore::Definition
