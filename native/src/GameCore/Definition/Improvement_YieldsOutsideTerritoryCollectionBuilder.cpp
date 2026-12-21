#include "GameCore/Definition/Improvement_YieldsOutsideTerritoryCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22011d0
GameCore::Definition::Improvement_YieldsOutsideTerritory * Improvement_YieldsOutsideTerritoryCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d8b0
    auto* row = new Improvement_YieldsOutsideTerritory();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x2201250
const char * Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_YieldsOutsideTerritories";
}

// Linux XP2 RVA 0x2201260
const char * Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType FROM Improvement_YieldsOutsideTerritories ORDER BY rowid";
}

} // namespace GameCore::Definition
