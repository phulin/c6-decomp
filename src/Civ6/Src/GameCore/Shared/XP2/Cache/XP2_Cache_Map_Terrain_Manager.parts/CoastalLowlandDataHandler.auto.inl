#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
namespace GameCore::Cache::Map::Terrain {
inline CoastalLowlandDataHandler::CoastalLowlandDataHandler(ParentType* pkParent) : CoastalLowlandDataModel(pkParent) {}
}
namespace GameCore::Cache::Map::Terrain {
inline void CoastalLowlandDataHandler::Update(const GameCore::Map::Terrain::CoastalLowlandDataModel& kSource) {
    m_aCoastalLowlands = kSource.*(&CoastalLowlandDataHandler::m_aCoastalLowlands);
}
}
