#include "GameCore/Definition/TechnologyRandomCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219a00
GameCore::Definition::TechnologyRandomCost * TechnologyRandomCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<TechnologyRandomCost>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCost(query->GetInt(1));
    row->SetTechnologyType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2219aa0
const char * TechnologyRandomCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TechnologyRandomCosts";
}

// Linux XP2 RVA 0x2219ab0
const char * TechnologyRandomCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Cost, TechnologyType FROM TechnologyRandomCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
