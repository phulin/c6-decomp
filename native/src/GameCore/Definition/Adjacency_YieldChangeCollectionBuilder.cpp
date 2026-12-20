#include "GameCore/Definition/Adjacency_YieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7900
GameCore::Definition::Adjacency_YieldChange * Adjacency_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Adjacency_YieldChange>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdjacentDistrict(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetAdjacentFeature(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetAdjacentImprovement(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetIsAdjacentNaturalWonder(query->GetBool(4));
    row->SetIsAdjacentResource(query->GetBool(5));
    row->SetAdjacentResourceClass(query->GetText(6));
    row->SetIsAdjacentRiver(query->GetBool(7));
    row->SetIsAdjacentSeaResource(query->GetBool(8));
    row->SetAdjacentTerrain(query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(9));
    row->SetIsAdjacentWonder(query->GetBool(10));
    row->SetDescription(query->GetText(11));
    row->SetID(query->GetText(12));
    row->SetObsoleteCivic(query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(13));
    row->SetObsoleteTech(query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(14));
    row->SetIsOtherDistrictAdjacent(query->GetBool(15));
    row->SetPrereqCivic(query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(16));
    row->SetPrereqTech(query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(17));
    row->SetIsSelf(query->GetBool(18));
    row->SetTilesRequired(query->GetInt(19));
    row->SetYieldChange(query->GetInt(20));
    row->SetYieldType(query->GetText(21));
    return row.release();
}

// Linux XP2 RVA 0x21e7ca0
const char * Adjacency_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Adjacency_YieldChanges";
}

// Linux XP2 RVA 0x21e7cb0
const char * Adjacency_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentDistrict, AdjacentFeature, AdjacentImprovement, AdjacentNaturalWonder, "
           "AdjacentResource, AdjacentResourceClass, AdjacentRiver, AdjacentSeaResource, AdjacentTerrain, "
           "AdjacentWonder, Description, ID, ObsoleteCivic, ObsoleteTech, OtherDistrictAdjacent, PrereqCivic, "
           "PrereqTech, Self, TilesRequired, YieldChange, YieldType FROM Adjacency_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
