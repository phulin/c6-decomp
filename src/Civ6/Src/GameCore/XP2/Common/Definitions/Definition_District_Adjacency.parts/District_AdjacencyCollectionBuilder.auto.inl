#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
namespace GameCore::Definition {
inline const char * District_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_Adjacencies";
}
}
namespace GameCore::Definition {
inline const char * District_AdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChangeId FROM District_Adjacencies ORDER BY rowid";
}
}
