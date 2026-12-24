#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/RouteCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Map/Route/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216920
GameCore::Definition::Route * RouteCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226d110
    auto* row = new Route();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetMovementCost(query->GetFloat(2));
    row->SetName(query->GetText(3));
    row->SetIsPlacementRequiresOwnedTile(query->GetBool(4));
    row->SetIsPlacementRequiresRoutePresent(query->GetBool(5));
    row->SetPlacementValue(query->GetInt(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqEra(nullptr);
    } else {
        row->SetPrereqEra(query->GetText(7));
    }
    row->SetRouteType(query->GetText(8));
    row->SetIsSupportsBridges(query->GetBool(9));
    return row;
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
