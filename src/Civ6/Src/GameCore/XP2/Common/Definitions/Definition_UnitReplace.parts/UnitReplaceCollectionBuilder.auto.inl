#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
namespace GameCore::Definition {
inline const char * UnitReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitReplaces";
}
}
namespace GameCore::Definition {
inline const char * UnitReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueUnitType, ReplacesUnitType FROM UnitReplaces ORDER BY rowid";
}
}
