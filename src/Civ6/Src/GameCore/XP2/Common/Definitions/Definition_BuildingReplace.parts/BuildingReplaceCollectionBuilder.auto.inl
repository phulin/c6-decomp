#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
namespace GameCore::Definition {
inline const char * BuildingReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BuildingReplaces";
}
}
namespace GameCore::Definition {
inline const char * BuildingReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueBuildingType, ReplacesBuildingType FROM BuildingReplaces ORDER BY rowid";
}
}
