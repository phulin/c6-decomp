#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209410
GameCore::Definition::RandomEvent_ImprovementPlacement * RandomEvent_ImprovementPlacementCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245e70
    auto* row = new RandomEvent_ImprovementPlacement();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22094b0
const char * RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Improvement_Placements";
}

// Linux XP2 RVA 0x22094c0
const char * RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, RandomEventType FROM RandomEvent_Improvement_Placements ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
