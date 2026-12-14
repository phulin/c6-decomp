#include "GameCore/Definition/RandomEvent_FeatureCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/random_event_feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209170
RandomEvent_Feature* RandomEvent_FeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomEvent_Feature>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2209210
const char* RandomEvent_FeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Features";
}

// Linux XP2 RVA 0x2209220
const char* RandomEvent_FeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, RandomEventType FROM RandomEvent_Features ORDER BY rowid";
}

} // namespace GameCore::Definition
