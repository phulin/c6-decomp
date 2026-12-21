#include "GameCore/Definition/GovernorReplaceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc020
GameCore::Definition::GovernorReplace * GovernorReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22373d0
    auto* row = new GovernorReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetReplacesGovernorType(query->GetText(1));
    row->SetUniqueGovernorType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fc0c0
const char * GovernorReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorReplaces";
}

// Linux XP2 RVA 0x21fc0d0
const char * GovernorReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ReplacesGovernorType, UniqueGovernorType FROM GovernorReplaces ORDER BY rowid";
}

} // namespace GameCore::Definition
