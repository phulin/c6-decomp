#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"

// Linux XP2 RVA 0x2a41620
void GameCore::Map::CityContainer::Uninitialize() {
}

// Linux XP2 RVA 0x2a41820
void GameCore::Map::CityContainer::Clear() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a415f0
CityContainer::CityContainer(GameCore::Map::IInstance * parent)
    : m_uiWidth(0), m_uiHeight(0), m_pkParent(parent) {}

// Linux XP2 RVA 0x2a41610
void CityContainer::Initialize(uint width, uint height) {
    m_uiWidth = width;
    m_uiHeight = height;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a41600
CityContainer::~CityContainer() = default;

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a41800
void CityContainer::AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {}

// Linux XP2 RVA 0x2a41810
void CityContainer::RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {}

} // namespace GameCore::Map
