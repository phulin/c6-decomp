#include "GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209840
GameCore::Definition::RandomEvent_PillagedBuilding * RandomEvent_PillagedBuildingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245fd0
    auto* row = new RandomEvent_PillagedBuilding();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22098e0
const char * RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_PillagedBuildings";
}

// Linux XP2 RVA 0x22098f0
const char * RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, RandomEventType FROM RandomEvent_PillagedBuildings ORDER BY rowid";
}

} // namespace GameCore::Definition
