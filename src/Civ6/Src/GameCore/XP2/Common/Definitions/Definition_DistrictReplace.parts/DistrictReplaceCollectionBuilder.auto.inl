#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
namespace GameCore::Definition {
inline const char * DistrictReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DistrictReplaces";
}
}
namespace GameCore::Definition {
inline const char * DistrictReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueDistrictType, ReplacesDistrictType FROM DistrictReplaces ORDER BY rowid";
}
}
