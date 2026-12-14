#include "GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/feature_floodplain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9390
Feature_Floodplain* Feature_FloodplainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Feature_Floodplain>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    return row.release();
}

// Linux XP2 RVA 0x21f9410
const char* Feature_FloodplainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_Floodplains";
}

// Linux XP2 RVA 0x21f9420
const char* Feature_FloodplainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType FROM Feature_Floodplains ORDER BY rowid";
}

} // namespace GameCore::Definition
