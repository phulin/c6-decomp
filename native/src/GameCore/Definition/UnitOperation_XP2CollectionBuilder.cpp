#include "GameCore/Definition/UnitOperation_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d860
GameCore::Definition::UnitOperation_XP2 * UnitOperation_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276150
    auto* row = new UnitOperation_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCO2Production(query->GetInt(1));
    row->SetIsIsDisabled(query->GetBool(2));
    row->SetOperationType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221d920
const char * UnitOperation_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitOperations_XP2";
}

// Linux XP2 RVA 0x221d930
const char * UnitOperation_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CO2Production, IsDisabled, OperationType FROM UnitOperations_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
