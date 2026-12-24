#include <utility>
#include "GameCore/Definition/ResourceValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23200c0
const char * ResourceValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Resource_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Resources as T3 on T3.ResourceType = T2.ResourceType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23200d0
void ResourceValidTerrainsPropertyBuilder::AssignProperty(Resource * resource, TerrainReferenceCollection && validTerrains) {
    resource->SetValidTerrains(std::move(validTerrains));
}

} // namespace GameCore::Definition
