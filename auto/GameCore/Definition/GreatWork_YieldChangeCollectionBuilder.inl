#pragma once
#include "GameCore/Definition/GreatWork_YieldChangeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GreatWork_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWork_YieldChanges";
}
}
namespace GameCore::Definition {
inline const char * GreatWork_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, YieldChange, YieldType FROM GreatWork_YieldChanges ORDER BY rowid";
}
}
