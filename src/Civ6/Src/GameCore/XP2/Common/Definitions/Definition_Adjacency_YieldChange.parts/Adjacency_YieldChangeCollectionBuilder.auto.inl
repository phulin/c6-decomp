#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
namespace GameCore::Definition {
inline const char * Adjacency_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Adjacency_YieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Adjacency_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentDistrict, AdjacentFeature, AdjacentImprovement, AdjacentNaturalWonder, "
           "AdjacentResource, AdjacentResourceClass, AdjacentRiver, AdjacentSeaResource, AdjacentTerrain, "
           "AdjacentWonder, Description, ID, ObsoleteCivic, ObsoleteTech, OtherDistrictAdjacent, PrereqCivic, "
           "PrereqTech, Self, TilesRequired, YieldChange, YieldType FROM Adjacency_YieldChanges ORDER BY rowid";
}
}
