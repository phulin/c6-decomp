#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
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
