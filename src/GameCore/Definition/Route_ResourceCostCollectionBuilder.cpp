#include "GameCore/Definition/Route_ResourceCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "GameCore/Map/Route/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216b20
GameCore::Definition::Route_ResourceCost * Route_ResourceCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226d440
    auto* row = new Route_ResourceCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildWithUnitCost(query->GetInt(1));
    row->SetResourceType(query->GetText(2));
    row->SetRouteType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2216be0
const char * Route_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Route_ResourceCosts";
}

// Linux XP2 RVA 0x2216bf0
const char * Route_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildWithUnitCost, ResourceType, RouteType FROM Route_ResourceCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
