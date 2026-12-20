#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

// Linux XP2 RVA 0x2d02890
void GameCore::Map::Region::Instance::Reset() {
}

// Linux XP2 RVA 0x2d02a00
void GameCore::Map::Region::Instance::Uninitialize() {
}

// Linux XP2 RVA 0x2002a60
GameCore::IDType GameCore::Map::Region::Instance::GetID() const {
    return m_id;
}

// Linux XP2 RVA 0x2127a80
int GameCore::Map::Region::Instance::GetPlotCount() const {
    return m_plotCount;
}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d029e0
Instance::~Instance() = default;

} // namespace GameCore::Map::Region
