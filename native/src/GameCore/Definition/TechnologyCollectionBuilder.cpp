#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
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
    // Linux XP2 RVA 0x22709c0
    auto* row = new Technology();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(1));
    }
    row->SetIsBarbarianFree(query->GetBool(2));
    row->SetCost(query->GetInt(3));
    row->SetIsCritical(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(5));
    }
    row->SetIsEmbarkAll(query->GetBool(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEmbarkUnitType(nullptr);
    } else {
        row->SetEmbarkUnitType(query->GetText(7));
    }
    row->SetEraType(query->GetText(8));
    row->SetName(query->GetText(9));
    row->SetIsRepeatable(query->GetBool(10));
    row->SetTechnologyType(query->GetText(11));
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUITreeRow(Optional<int>(nullptr));
    } else {
        row->SetUITreeRow(Optional<int>(query->GetInt(12)));
    }
    return row;
}

} // namespace GameCore::Definition
