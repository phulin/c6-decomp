#include "GameCore/Definition/Feature_AdjacentYieldCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9260
GameCore::Definition::Feature_AdjacentYield * Feature_AdjacentYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234970
    auto* row = new Feature_AdjacentYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f9320
const char * Feature_AdjacentYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_AdjacentYields";
}

// Linux XP2 RVA 0x21f9330
const char * Feature_AdjacentYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, YieldChange, YieldType FROM Feature_AdjacentYields ORDER BY rowid";
}

} // namespace GameCore::Definition
