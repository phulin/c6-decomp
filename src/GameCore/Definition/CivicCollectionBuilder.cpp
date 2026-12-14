#include "Database/Interfaces.hpp"
#include "GameCore/Player/Culture.hpp"
#include <memory>
#include "GameCore/Definition/CivicCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef2e0
Civic* CivicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Civic>(Civic::Create());
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdvisorType(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetIsBarbarianFree(query->GetBool(2));
    row->SetCivicType(query->GetText(3));
    row->SetCost(query->GetInt(4));
    row->SetDescription(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetIsEmbarkAll(query->GetBool(6));
    row->SetEmbarkUnitType(query->ColumnType(7) == Database::Null ? nullptr : query->GetText(7));
    row->SetEraType(query->GetText(8));
    row->SetName(query->GetText(9));
    row->SetIsRepeatable(query->GetBool(10));
    row->SetUITreeRow(query->ColumnType(11) == Database::Null ? std::nullopt : std::optional{query->GetInt(11)});
    return row.release();
}

// Linux XP2 RVA 0x21ef520
const char* CivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics";
}

// Linux XP2 RVA 0x21ef530
const char* CivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, CivicType, Cost, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, UITreeRow FROM Civics ORDER BY rowid";
}

} // namespace GameCore::Definition
