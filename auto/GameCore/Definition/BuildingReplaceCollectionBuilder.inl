#pragma once
#include "GameCore/Definition/BuildingReplaceCollectionBuilder.hpp"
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
