#include "GameCore/Definition/Strategy_PriorityCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22190a0
GameCore::Definition::Strategy_Priority * Strategy_PriorityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270660
    auto* row = new Strategy_Priority();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetListType(query->GetText(1));
    row->SetStrategyType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2219140
const char * Strategy_PriorityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Strategy_Priorities";
}

// Linux XP2 RVA 0x2219150
const char * Strategy_PriorityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ListType, StrategyType FROM Strategy_Priorities ORDER BY rowid";
}

} // namespace GameCore::Definition
