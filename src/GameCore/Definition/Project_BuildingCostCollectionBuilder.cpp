#include "GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22068c0
GameCore::Definition::Project_BuildingCost * Project_BuildingCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2242fe0
    auto* row = new Project_BuildingCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetConsumedBuildingType(query->GetText(1));
    row->SetProjectType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2206960
const char * Project_BuildingCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_BuildingCosts";
}

// Linux XP2 RVA 0x2206970
const char * Project_BuildingCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConsumedBuildingType, ProjectType FROM Project_BuildingCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
