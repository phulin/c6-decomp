#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/TerrainReferenceCollection.hpp"

namespace GameCore::Definition {

class ResourceValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x23200c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23200d0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

} // namespace GameCore::Definition
