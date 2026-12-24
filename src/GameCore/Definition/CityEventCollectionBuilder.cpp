#include "GameCore/Definition/CityEventCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CityEvent.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eed80
GameCore::Definition::CityEvent * CityEventCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2228420
    auto* row = new CityEvent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEventType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21eee00
const char * CityEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CityEvents";
}

// Linux XP2 RVA 0x21eee10
const char * CityEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EventType FROM CityEvents ORDER BY rowid";
}

} // namespace GameCore::Definition
