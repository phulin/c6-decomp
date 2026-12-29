#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
namespace GameCore::Definition {
inline const char * MutuallyExclusiveBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MutuallyExclusiveBuildings";
}
}
namespace GameCore::Definition {
inline const char * MutuallyExclusiveBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, MutuallyExclusiveBuilding FROM MutuallyExclusiveBuildings ORDER BY rowid";
}
}
