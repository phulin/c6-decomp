#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"

// Linux XP2 RVA 0x2d027a0
bool GameCore::Map::Landmass::Instance::IsWater() const {
    return m_bWater;
}

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2d026c0
Instance::~Instance() = default;

} // namespace GameCore::Map::Landmass

namespace GameCore::Map {

// Linux XP2 RVA 0x2907710
int Landmass::Instance::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x2cefcd0
void Landmass::Instance::SetID(int iID) {
    m_iID = iID;
}

// Linux XP2 RVA 0x2907700
int Landmass::Instance::GetPlotCount() const {
    return m_iNumPlots;
}

// Linux XP2 RVA 0x2d19d20
const GameCore::PlotCoord & Landmass::Instance::GetCentroid() const {
    return m_kCentroid;
}

} // namespace GameCore::Map
