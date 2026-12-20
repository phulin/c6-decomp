#include "GameCore/Definition/RouteCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Map/Route/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216920
GameCore::Definition::Route * RouteCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Route>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetMovementCost(query->GetFloat(2));
    row->SetName(query->GetText(3));
    row->SetIsPlacementRequiresOwnedTile(query->GetBool(4));
    row->SetIsPlacementRequiresRoutePresent(query->GetBool(5));
    row->SetPlacementValue(query->GetInt(6));
    row->SetPrereqEra(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    row->SetRouteType(query->GetText(8));
    row->SetIsSupportsBridges(query->GetBool(9));
    return row.release();
}

// Linux XP2 RVA 0x2216ac0
const char * RouteCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Routes";
}

// Linux XP2 RVA 0x2216ad0
const char * RouteCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, MovementCost, Name, PlacementRequiresOwnedTile, "
           "PlacementRequiresRoutePresent, PlacementValue, PrereqEra, RouteType, SupportsBridges FROM Routes "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
