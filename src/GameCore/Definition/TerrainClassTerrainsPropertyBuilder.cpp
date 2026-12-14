#include "GameCore/Definition/TerrainClassTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/terrain_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323290
const char* TerrainClassTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join TerrainClass_Terrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join TerrainClasses as T3 on T3.TerrainClassType = T2.TerrainClassType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23232a0
void TerrainClassTerrainsPropertyBuilder::AssignProperty(
    TerrainClass* row, TerrainReferenceCollection&& value) {
    row->SetTerrains(std::move(value));
}

} // namespace GameCore::Definition
