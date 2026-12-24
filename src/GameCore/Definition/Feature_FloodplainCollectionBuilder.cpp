#include "GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9390
GameCore::Definition::Feature_Floodplain * Feature_FloodplainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234af0
    auto* row = new Feature_Floodplain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21f9410
const char * Feature_FloodplainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_Floodplains";
}

// Linux XP2 RVA 0x21f9420
const char * Feature_FloodplainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType FROM Feature_Floodplains ORDER BY rowid";
}

} // namespace GameCore::Definition
