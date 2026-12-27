#pragma once
#include "GameCore/Definition/Improvement_AdjacencyCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Improvement_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_Adjacencies";
}
}
namespace GameCore::Definition {
inline const char * Improvement_AdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, YieldChangeId FROM Improvement_Adjacencies ORDER BY rowid";
}
}
