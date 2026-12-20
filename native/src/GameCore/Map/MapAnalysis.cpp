#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

// Linux XP2 RVA 0x2cf55b0
void GameCore::Map::MapAnalysis::Initialize() {
    this->m_isInitialized = true;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf54a0
MapAnalysis::MapAnalysis() = default;

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d07170
const eastl::vector<GameCore::PlotCoord, eastl::allocator> & MapAnalysis::GetChokePoints() {
    return m_chokePoints;
}

// Linux XP2 RVA 0x2d063a0
const eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator> & MapAnalysis::GetChokePointLines() {
    return m_storedChokePoints;
}

} // namespace GameCore::Map
