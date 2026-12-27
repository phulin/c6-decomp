#include "GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209980
GameCore::Definition::RandomEvent_PillagedDistrict * RandomEvent_PillagedDistrictCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246040
    auto* row = new RandomEvent_PillagedDistrict();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2209a20
const char * RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_PillagedDistricts";
}

// Linux XP2 RVA 0x2209a30
const char * RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, RandomEventType FROM RandomEvent_PillagedDistricts ORDER BY rowid";
}

} // namespace GameCore::Definition
