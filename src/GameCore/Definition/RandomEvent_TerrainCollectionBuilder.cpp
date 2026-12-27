#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209bc0
GameCore::Definition::RandomEvent_Terrain * RandomEvent_TerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246120
    auto* row = new RandomEvent_Terrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRandomEventType(query->GetText(1));
    row->SetTerrainType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2209c60
const char * RandomEvent_TerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Terrains";
}

// Linux XP2 RVA 0x2209c70
const char * RandomEvent_TerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RandomEventType, TerrainType FROM RandomEvent_Terrains ORDER BY rowid";
}

} // namespace GameCore::Definition
