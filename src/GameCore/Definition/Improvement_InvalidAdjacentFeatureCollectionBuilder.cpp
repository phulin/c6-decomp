#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/improvement_invalid_adjacent_feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200070
Improvement_InvalidAdjacentFeature* Improvement_InvalidAdjacentFeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Improvement_InvalidAdjacentFeature>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2200110
const char* Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_InvalidAdjacentFeatures";
}

// Linux XP2 RVA 0x2200120
const char* Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ImprovementType FROM Improvement_InvalidAdjacentFeatures ORDER BY rowid";
}

} // namespace GameCore::Definition
