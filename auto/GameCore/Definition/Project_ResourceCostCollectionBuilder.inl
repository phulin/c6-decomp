#pragma once
#include "GameCore/Definition/Project_ResourceCostCollectionBuilder.hpp"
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
