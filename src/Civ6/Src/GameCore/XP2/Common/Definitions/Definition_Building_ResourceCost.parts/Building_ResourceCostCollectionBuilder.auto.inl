#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"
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
