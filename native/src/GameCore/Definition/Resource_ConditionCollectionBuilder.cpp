#include "GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22159c0
GameCore::Definition::Resource_Condition * Resource_ConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c4b0
    auto* row = new Resource_Condition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceType(query->GetText(1));
    row->SetIsUnlocksFromEffect(query->GetBool(2));
    return row;
}

// Linux XP2 RVA 0x2215a60
const char * Resource_ConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Conditions";
}

// Linux XP2 RVA 0x2215a70
const char * Resource_ConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, UnlocksFromEffect FROM Resource_Conditions ORDER BY rowid";
}

} // namespace GameCore::Definition
