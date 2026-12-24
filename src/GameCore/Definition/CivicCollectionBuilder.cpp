#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivicCollectionBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef520
const char * CivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics";
}

// Linux XP2 RVA 0x21ef530
const char * CivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, CivicType, Cost, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, UITreeRow FROM Civics ORDER BY rowid";
}

// Linux XP2 RVA 0x21ef2e0
Civic * CivicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2228540
    auto* row = new Civic();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(1));
    }
    row->SetIsBarbarianFree(query->GetBool(2));
    row->SetCivicType(query->GetText(3));
    row->SetCost(query->GetInt(4));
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
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUITreeRow(Optional<int>(nullptr));
    } else {
        row->SetUITreeRow(Optional<int>(query->GetInt(11)));
    }
    return row;
}

} // namespace GameCore::Definition
