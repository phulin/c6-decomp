#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Route_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Map/Route/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216da0
GameCore::Definition::Route_XP2 * Route_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226d930
    auto* row = new Route_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBuildOnlyWithUnit(query->GetBool(1));
    row->SetBuildWithUnitChargeCost(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(3));
    }
    row->SetRouteType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x2216ea0
const char * Route_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Routes_XP2";
}

// Linux XP2 RVA 0x2216eb0
const char * Route_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildOnlyWithUnit, BuildWithUnitChargeCost, PrereqTech, RouteType FROM Routes_XP2 "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
