#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Terrain.h"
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
