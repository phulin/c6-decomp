#pragma once
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
namespace GameCore::Map {
inline const eastl::vector<GameCore::PlotCoord, eastl::allocator> & MapAnalysis::GetChokePoints() {
    return m_chokePoints;
}
}
namespace GameCore::Map {
inline const eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator> & MapAnalysis::GetChokePointLines() {
    return m_storedChokePoints;
}
}
namespace GameCore::Map {
inline void MapAnalysis::PruneInterior() {
    m_regions[0].PruneUnitFaces();
    LogRegions();
}
}
