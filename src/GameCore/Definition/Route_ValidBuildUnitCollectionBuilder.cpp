#include "GameCore/Definition/Route_ValidBuildUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216c40
GameCore::Definition::Route_ValidBuildUnit * Route_ValidBuildUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226d6c0
    auto* row = new Route_ValidBuildUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRouteType(query->GetText(1));
    row->SetUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2216ce0
const char * Route_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Route_ValidBuildUnits";
}

// Linux XP2 RVA 0x2216cf0
const char * Route_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RouteType, UnitType FROM Route_ValidBuildUnits ORDER BY rowid";
}

} // namespace GameCore::Definition
