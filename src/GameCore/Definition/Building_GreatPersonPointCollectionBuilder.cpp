#include "GameCore/Definition/Building_GreatPersonPointCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edd30
GameCore::Definition::Building_GreatPersonPoint * Building_GreatPersonPointCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22270b0
    auto* row = new Building_GreatPersonPoint();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetGreatPersonClassType(query->GetText(2));
    row->SetPointsPerTurn(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21eddf0
const char * Building_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_GreatPersonPoints";
}

// Linux XP2 RVA 0x21ede00
const char * Building_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, GreatPersonClassType, PointsPerTurn FROM Building_GreatPersonPoints "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
