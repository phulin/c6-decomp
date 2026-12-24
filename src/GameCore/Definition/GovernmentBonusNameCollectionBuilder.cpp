#include "GameCore/Definition/GovernmentBonusNameCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fae90
GameCore::Definition::GovernmentBonusName * GovernmentBonusNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236300
    auto* row = new GovernmentBonusName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernmentBonusType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21faf10
const char * GovernmentBonusNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernmentBonusNames";
}

// Linux XP2 RVA 0x21faf20
const char * GovernmentBonusNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernmentBonusType FROM GovernmentBonusNames ORDER BY rowid";
}

} // namespace GameCore::Definition
