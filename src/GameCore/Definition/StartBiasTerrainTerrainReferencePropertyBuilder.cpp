#include "GameCore/Definition/StartBiasTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321090
const char * StartBiasTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join StartBiasTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23210a0
void StartBiasTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain * row, const GameCore::Definition::Terrain * value) {
    row->SetTerrainReference(value);
}

} // namespace GameCore::Definition
