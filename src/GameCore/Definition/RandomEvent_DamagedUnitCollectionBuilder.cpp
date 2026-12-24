#include "GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209030
GameCore::Definition::RandomEvent_DamagedUnit * RandomEvent_DamagedUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245d10
    auto* row = new RandomEvent_DamagedUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRandomEventType(query->GetText(1));
    row->SetUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22090d0
const char * RandomEvent_DamagedUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_DamagedUnits";
}

// Linux XP2 RVA 0x22090e0
const char * RandomEvent_DamagedUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RandomEventType, UnitType FROM RandomEvent_DamagedUnits ORDER BY rowid";
}

} // namespace GameCore::Definition
