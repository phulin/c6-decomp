#pragma once
#include "GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Project_BuildingCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_BuildingCosts";
}
}
namespace GameCore::Definition {
inline const char * Project_BuildingCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConsumedBuildingType, ProjectType FROM Project_BuildingCosts ORDER BY rowid";
}
}
