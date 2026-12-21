#include "GameCore/Definition/Feature_YieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9880
GameCore::Definition::Feature_YieldChange * Feature_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234ed0
    auto* row = new Feature_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f9940
const char * Feature_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_YieldChanges";
}

// Linux XP2 RVA 0x21f9950
const char * Feature_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, YieldChange, YieldType FROM Feature_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
