#include "GameCore/Definition/StartingCivicCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartingCivic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22189e0
GameCore::Definition::StartingCivic * StartingCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226fa70
    auto* row = new StartingCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetEra(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2218a80
const char * StartingCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingCivics";
}

// Linux XP2 RVA 0x2218a90
const char * StartingCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, Era FROM StartingCivics ORDER BY rowid";
}

} // namespace GameCore::Definition
