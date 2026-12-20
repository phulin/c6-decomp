#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TechnologyCollectionBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22198c0
const char * TechnologyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Technologies";
}

// Linux XP2 RVA 0x22198d0
const char * TechnologyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, Cost, Critical, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, TechnologyType, UITreeRow FROM Technologies ORDER BY rowid";
}

// Linux XP2 RVA 0x2219660
Technology * TechnologyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Technology>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdvisorType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsBarbarianFree(query->GetBool(2));
    row->SetCost(query->GetInt(3));
    row->SetIsCritical(query->GetBool(4));
    row->SetDescription(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetIsEmbarkAll(query->GetBool(6));
    row->SetEmbarkUnitType(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    row->SetEraType(query->GetText(8));
    row->SetName(query->GetText(9));
    row->SetIsRepeatable(query->GetBool(10));
    row->SetTechnologyType(query->GetText(11));
    row->SetUITreeRow(query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(12)));
    return row.release();
}

} // namespace GameCore::Definition
