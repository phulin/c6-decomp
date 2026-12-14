#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/random_event_terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209bc0
RandomEvent_Terrain* RandomEvent_TerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomEvent_Terrain>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRandomEventType(query->GetText(1));
    row->SetTerrainType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2209c60
const char* RandomEvent_TerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Terrains";
}

// Linux XP2 RVA 0x2209c70
const char* RandomEvent_TerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RandomEventType, TerrainType FROM RandomEvent_Terrains ORDER BY rowid";
}

} // namespace GameCore::Definition
