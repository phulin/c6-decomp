#include "GameCore/Definition/GreatWork_YieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe2c0
GameCore::Definition::GreatWork_YieldChange * GreatWork_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239640
    auto* row = new GreatWork_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21fe380
const char * GreatWork_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWork_YieldChanges";
}

// Linux XP2 RVA 0x21fe390
const char * GreatWork_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, YieldChange, YieldType FROM GreatWork_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
