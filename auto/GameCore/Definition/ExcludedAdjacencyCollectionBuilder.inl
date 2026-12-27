#pragma once
#include "GameCore/Definition/ExcludedAdjacencyCollectionBuilder.hpp"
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
