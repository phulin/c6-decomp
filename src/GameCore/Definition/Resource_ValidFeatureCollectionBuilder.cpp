#include "GameCore/Definition/Resource_ValidFeatureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216660
GameCore::Definition::Resource_ValidFeature * Resource_ValidFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226cf20
    auto* row = new Resource_ValidFeature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2216700
const char * Resource_ValidFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_ValidFeatures";
}

// Linux XP2 RVA 0x2216710
const char * Resource_ValidFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ResourceType FROM Resource_ValidFeatures ORDER BY rowid";
}

} // namespace GameCore::Definition
