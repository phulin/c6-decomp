#include "GameCore/Definition/Terrain_YieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a060
GameCore::Definition::Terrain_YieldChange * Terrain_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22727e0
    auto* row = new Terrain_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTerrainType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221a120
const char * Terrain_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Terrain_YieldChanges";
}

// Linux XP2 RVA 0x221a130
const char * Terrain_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TerrainType, YieldChange, YieldType FROM Terrain_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
