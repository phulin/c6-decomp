#include "GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/random_event_yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209d40
RandomEvent_Yield* RandomEvent_YieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomEvent_Yield>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAmount(query->GetInt(1));
    row->SetFeatureType(query->GetText(2));
    row->SetPercentage(query->GetInt(3));
    row->SetRandomEventType(query->GetText(4));
    row->SetIsReplaceFeature(query->GetBool(5));
    row->SetTurn(query->ColumnType(6) == Database::Null ? std::nullopt : std::optional{query->GetInt(6)});
    row->SetYieldType(query->GetText(7));
    return row.release();
}

// Linux XP2 RVA 0x2209ed0
const char* RandomEvent_YieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Yields";
}

// Linux XP2 RVA 0x2209ee0
const char* RandomEvent_YieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Amount, FeatureType, Percentage, RandomEventType, ReplaceFeature, Turn, YieldType FROM"
           " RandomEvent_Yields ORDER BY rowid";
}

} // namespace GameCore::Definition
