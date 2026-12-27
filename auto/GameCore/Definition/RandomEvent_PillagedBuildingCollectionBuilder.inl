#pragma once
#include "GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"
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
