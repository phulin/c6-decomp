#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedBuilding.h"
namespace GameCore::Definition {
inline const char * RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_PillagedBuildings";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, RandomEventType FROM RandomEvent_PillagedBuildings ORDER BY rowid";
}
}
