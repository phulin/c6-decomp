#include "GameCore/Definition/StartingGovernmentCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218ae0
GameCore::Definition::StartingGovernment * StartingGovernmentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226fce0
    auto* row = new StartingGovernment();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsChange(query->GetBool(1));
    row->SetEra(query->GetText(2));
    row->SetGovernment(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2218ba0
const char * StartingGovernmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingGovernments";
}

// Linux XP2 RVA 0x2218bb0
const char * StartingGovernmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Change, Era, Government FROM StartingGovernments ORDER BY rowid";
}

} // namespace GameCore::Definition
