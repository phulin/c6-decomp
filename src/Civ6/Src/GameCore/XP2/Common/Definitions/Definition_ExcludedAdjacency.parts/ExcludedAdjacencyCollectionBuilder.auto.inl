#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.h"
namespace GameCore::Definition {
inline const char * ExcludedAdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedAdjacencies";
}
}
namespace GameCore::Definition {
inline const char * ExcludedAdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TraitType, YieldChangeId FROM ExcludedAdjacencies ORDER BY rowid";
}
}
