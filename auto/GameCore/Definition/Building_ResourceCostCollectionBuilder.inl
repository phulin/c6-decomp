#pragma once
#include "GameCore/Definition/Building_ResourceCostCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Building_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_ResourceCosts";
}
}
namespace GameCore::Definition {
inline const char * Building_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, PerTurnMaintenanceCost, ResourceType, StartProductionCost FROM "
           "Building_ResourceCosts ORDER BY rowid";
}
}
