#pragma once
#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomEvent_TerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Terrains";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_TerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RandomEventType, TerrainType FROM RandomEvent_Terrains ORDER BY rowid";
}
}
