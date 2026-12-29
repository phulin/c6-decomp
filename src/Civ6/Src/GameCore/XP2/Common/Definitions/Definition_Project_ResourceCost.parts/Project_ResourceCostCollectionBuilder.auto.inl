#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"
namespace GameCore::Definition {
inline const char * Project_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_ResourceCosts";
}
}
namespace GameCore::Definition {
inline const char * Project_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ProjectType, ResourceType, StartProductionCost FROM Project_ResourceCosts ORDER BY "
           "rowid";
}
}
