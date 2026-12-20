#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/CityContainer.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a415f0
CityContainer::CityContainer(IInstance* parent)
    : m_uiWidth(0), m_uiHeight(0), m_pkParent(parent) {}

// Linux XP2 RVA 0x2a41600
CityContainer::~CityContainer() = default;

// Linux XP2 RVA 0x2a41610
void CityContainer::Initialize(unsigned int width, unsigned int height) {
    m_uiWidth = width;
    m_uiHeight = height;
}

// XP2 keeps the authoritative city identity on the plot. Each of the
// following four entry points is a single ret in the pinned image.
// Linux XP2 RVA 0x2a41620
void CityContainer::Uninitialize() {}

// Linux XP2 RVA 0x2a41800
void CityContainer::AddCity(const GameCore::Player::ComponentID&, const Simulation::PlotCoord&) {}

// Linux XP2 RVA 0x2a41810
void CityContainer::RemoveCity(const GameCore::Player::ComponentID&, const Simulation::PlotCoord&) {}

// Linux XP2 RVA 0x2a41820
void CityContainer::Clear() {}

// Linux XP2 RVA 0x2c8a870
GameCore::Player::ComponentID CityContainer::GetCity(int x, int y) const {
    return GetCity(Simulation::PlotCoord{x, y});
}

} // namespace GameCore::Map

namespace Simulation::Map {

LiveCityMap::LiveCityMap(const GameCore::Map::Improvement::Yields& rules) : yields(&rules) {}

} // namespace Simulation::Map
