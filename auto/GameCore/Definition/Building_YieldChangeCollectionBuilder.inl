#pragma once
#include "GameCore/Definition/Building_YieldChangeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Building_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Building_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_YieldChanges ORDER BY rowid";
}
}
