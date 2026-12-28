#pragma once
#include "GameCore/Cache/Map/Terrain/CoastalLowlandDataHandler.hpp"
namespace GameCore::Cache::Map::Terrain {
inline CoastalLowlandDataHandler::CoastalLowlandDataHandler(ParentType* pkParent) : CoastalLowlandDataModel(pkParent) {}
}
namespace GameCore::Cache::Map::Terrain {
inline void CoastalLowlandDataHandler::Update(const GameCore::Map::Terrain::CoastalLowlandDataModel& kSource) {
    m_aCoastalLowlands = kSource.*(&CoastalLowlandDataHandler::m_aCoastalLowlands);
}
}
