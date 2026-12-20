#include "GameCore/Definition/TerrainValidResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322f70
const char* TerrainValidResourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Resource_ValidTerrains as T2 on T2.ResourceType = T1.ResourceType "
           "inner join Terrains as T3 on T3.TerrainType = T2.TerrainType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322fb0
void TerrainValidResourcesPropertyBuilder::AssignProperty(
    Terrain* row, ResourceReferenceCollection&& value) {
    row->SetValidResources(std::move(value));
}

} // namespace GameCore::Definition
