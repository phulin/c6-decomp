#include "GameCore/Definition/Building_ResourceCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_ResourceCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee140
GameCore::Definition::Building_ResourceCost * Building_ResourceCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227590
    auto* row = new Building_ResourceCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetPerTurnMaintenanceCost(query->GetInt(2));
    row->SetResourceType(query->GetText(3));
    row->SetStartProductionCost(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x21ee220
const char * Building_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_ResourceCosts";
}

// Linux XP2 RVA 0x21ee230
const char * Building_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, PerTurnMaintenanceCost, ResourceType, StartProductionCost FROM "
           "Building_ResourceCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
