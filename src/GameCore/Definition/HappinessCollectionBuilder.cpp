#include "GameCore/Definition/HappinessCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/Happiness.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe410
Happiness* HappinessCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Happiness>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGrowthModifier(query->ColumnType(1) == Database::Null ? std::nullopt : std::optional{query->GetFloat(1)});
    row->SetHappinessType(query->GetText(2));
    row->SetMaximumAmenityScore(query->ColumnType(3) == Database::Null ? std::nullopt : std::optional{query->GetInt(3)});
    row->SetMinimumAmenityScore(query->ColumnType(4) == Database::Null ? std::nullopt : std::optional{query->GetInt(4)});
    row->SetName(query->GetText(5));
    row->SetNonFoodYieldModifier(query->ColumnType(6) == Database::Null ? std::nullopt : std::optional{query->GetFloat(6)});
    row->SetRebellionPoints(query->GetInt(7));
    return row.release();
}

// Linux XP2 RVA 0x21fe660
const char* HappinessCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Happinesses";
}

// Linux XP2 RVA 0x21fe670
const char* HappinessCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GrowthModifier, HappinessType, MaximumAmenityScore, MinimumAmenityScore, Name, "
           "NonFoodYieldModifier, RebellionPoints FROM Happinesses ORDER BY rowid";
}

} // namespace GameCore::Definition
