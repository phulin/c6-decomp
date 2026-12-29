#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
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
