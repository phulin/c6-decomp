#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/random_event_improvement_placement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209410
RandomEvent_ImprovementPlacement* RandomEvent_ImprovementPlacementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomEvent_ImprovementPlacement>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x22094b0
const char* RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Improvement_Placements";
}

// Linux XP2 RVA 0x22094c0
const char* RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, RandomEventType FROM RandomEvent_Improvement_Placements ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
