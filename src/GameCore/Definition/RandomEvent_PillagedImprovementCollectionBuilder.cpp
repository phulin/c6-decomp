#include "GameCore/Definition/RandomEvent_PillagedImprovementCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209a80
GameCore::Definition::RandomEvent_PillagedImprovement * RandomEvent_PillagedImprovementCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22460b0
    auto* row = new RandomEvent_PillagedImprovement();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2209b20
const char * RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_PillagedImprovements";
}

// Linux XP2 RVA 0x2209b30
const char * RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, RandomEventType FROM RandomEvent_PillagedImprovements ORDER BY rowid";
}

} // namespace GameCore::Definition
