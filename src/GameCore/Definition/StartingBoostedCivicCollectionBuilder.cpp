#include "GameCore/Definition/StartingBoostedCivicCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218580
GameCore::Definition::StartingBoostedCivic * StartingBoostedCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226f0e0
    auto* row = new StartingBoostedCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetEra(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2218620
const char * StartingBoostedCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBoostedCivics";
}

// Linux XP2 RVA 0x2218630
const char * StartingBoostedCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, Era FROM StartingBoostedCivics ORDER BY rowid";
}

} // namespace GameCore::Definition
