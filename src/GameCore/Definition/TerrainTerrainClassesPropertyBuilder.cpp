#include "GameCore/Definition/TerrainTerrainClassesPropertyBuilder.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322bf0
const char* TerrainTerrainClassesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TerrainClasses as T1 "
           "inner join TerrainClass_Terrains as T2 on T2.TerrainClassType = T1.TerrainClassType "
           "inner join Terrains as T3 on T3.TerrainType = T2.TerrainType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322c80
void TerrainTerrainClassesPropertyBuilder::AssignProperty(
    Terrain* row, TerrainClassReferenceCollection&& value) {
    row->SetTerrainClasses(std::move(value));
}

} // namespace GameCore::Definition
