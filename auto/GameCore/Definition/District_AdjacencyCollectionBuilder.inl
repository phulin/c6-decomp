#pragma once
#include "GameCore/Definition/District_AdjacencyCollectionBuilder.hpp"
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
