#pragma once
#include "GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"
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
