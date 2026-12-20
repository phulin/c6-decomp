#include "GameCore/Definition/StartingBuildingCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218840
GameCore::Definition::StartingBuilding * StartingBuildingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<StartingBuilding>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuilding(query->GetText(1));
    row->SetDistrict(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetEra(query->GetText(3));
    row->SetMinDifficulty(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetIsMinorOnly(query->GetBool(5));
    return row.release();
}

// Linux XP2 RVA 0x2218980
const char * StartingBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBuildings";
}

// Linux XP2 RVA 0x2218990
const char * StartingBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, District, Era, MinDifficulty, MinorOnly FROM StartingBuildings ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
