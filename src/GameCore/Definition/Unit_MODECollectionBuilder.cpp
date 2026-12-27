#include "GameCore/Definition/Unit_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e4d0
GameCore::Definition::Unit_MODE * Unit_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277230
    auto* row = new Unit_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionCharges(query->GetInt(1));
    row->SetUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x221e570
const char * Unit_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units_MODE";
}

// Linux XP2 RVA 0x221e580
const char * Unit_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionCharges, UnitType FROM Units_MODE ORDER BY rowid";
}

} // namespace GameCore::Definition
