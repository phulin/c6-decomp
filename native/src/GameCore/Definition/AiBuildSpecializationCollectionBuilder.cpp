#include "GameCore/Definition/AiBuildSpecializationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e85b0
GameCore::Definition::AiBuildSpecialization * AiBuildSpecializationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<AiBuildSpecialization>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingYield(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsIncludeDefense(query->GetBool(2));
    row->SetIsIncludeMilitaryUnits(query->GetBool(3));
    row->SetIsIncludePopulation(query->GetBool(4));
    row->SetIsIncludeTradeUnits(query->GetBool(5));
    row->SetPrioritizationYield(query->GetText(6));
    row->SetPriorityOffset(query->GetInt(7));
    row->SetSpecializationType(query->GetText(8));
    return row.release();
}

// Linux XP2 RVA 0x21e8730
const char * AiBuildSpecializationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiBuildSpecializations";
}

// Linux XP2 RVA 0x21e8740
const char * AiBuildSpecializationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingYield, IncludeDefense, IncludeMilitaryUnits, IncludePopulation, "
           "IncludeTradeUnits, PrioritizationYield, PriorityOffset, SpecializationType FROM "
           "AiBuildSpecializations ORDER BY rowid";
}

} // namespace GameCore::Definition
