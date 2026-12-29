#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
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
