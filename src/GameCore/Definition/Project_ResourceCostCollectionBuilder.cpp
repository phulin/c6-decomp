#include "GameCore/Definition/Project_ResourceCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206e00
GameCore::Definition::Project_ResourceCost * Project_ResourceCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243590
    auto* row = new Project_ResourceCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetProjectType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    row->SetStartProductionCost(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x2206ec0
const char * Project_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_ResourceCosts";
}

// Linux XP2 RVA 0x2206ed0
const char * Project_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ProjectType, ResourceType, StartProductionCost FROM Project_ResourceCosts ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
