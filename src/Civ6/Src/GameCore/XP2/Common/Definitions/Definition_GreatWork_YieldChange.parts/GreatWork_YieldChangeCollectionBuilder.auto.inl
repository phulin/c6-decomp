#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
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
