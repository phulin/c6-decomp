#include "GameCore/Definition/StartBiasFeatureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217c60
GameCore::Definition::StartBiasFeature * StartBiasFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e510
    auto* row = new StartBiasFeature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetFeatureType(query->GetText(2));
    row->SetTier(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x2217d20
const char * StartBiasFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasFeatures";
}

// Linux XP2 RVA 0x2217d30
const char * StartBiasFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, FeatureType, Tier FROM StartBiasFeatures ORDER BY rowid";
}

} // namespace GameCore::Definition
