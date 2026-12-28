#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "au/GameCore/Map/CityContainer.cpp.h"

// Linux XP2 RVA 0x2a41620
void GameCore::Map::CityContainer::Uninitialize() {
}

// Linux XP2 RVA 0x2a41820
void GameCore::Map::CityContainer::Clear() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a415f0
CityContainer::CityContainer(GameCore::Map::IInstance * parent)
    : m_pkParent(parent) {
    m_uiWidth = 0;
    m_uiHeight = 0;
}

// Linux XP2 RVA 0x2a41610
void CityContainer::Initialize(uint width, uint height) {
    m_uiWidth = width;
    m_uiHeight = height;
}

} // namespace GameCore::Map

namespace GameCore::Map {


} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a41800
void CityContainer::AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {}

// Linux XP2 RVA 0x2a41810
void CityContainer::RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {}

} // namespace GameCore::Map

namespace GameCore::Map {

static const GameCore::Player::ComponentID ms_kEmptyCityID;
static const GameCore::Map::Plot::CityAttributes ms_kEmptyCityAttributes;

// Linux XP2 RVA 0x2a41630
GameCore::Player::ComponentID CityContainer::GetCity(uint index) const {
    const auto* plot = m_pkParent->GetPlot(static_cast<int>(index));
    if (!plot || !plot->GetCityAttributes().IsCity()) return ms_kEmptyCityID;
    return plot->GetCityAttributes().GetOwningCity();
}

// Linux XP2 RVA 0x2a416a0
GameCore::Player::ComponentID CityContainer::GetCity(const PlotCoord& location) const {
    const auto* plot = m_pkParent->GetPlot(location);
    if (!plot || !plot->GetCityAttributes().IsCity()) return ms_kEmptyCityID;
    return plot->GetCityAttributes().GetOwningCity();
}

// Linux XP2 RVA 0x2c8a870
GameCore::Player::ComponentID CityContainer::GetCity(int x, int y) const {
    return GetCity(PlotCoord(x, y));
}

// Linux XP2 RVA 0x2c8a8b0
GameCore::Player::ComponentID CityContainer::GetDistrict(int x, int y) const {
    return GetDistrict(PlotCoord(x, y));
}

// Linux XP2 RVA 0x2a41710
GameCore::Player::ComponentID CityContainer::GetDistrict(uint index) const {
    const auto* plot = m_pkParent->GetPlot(static_cast<int>(index));
    if (!plot) return ms_kEmptyCityID;
    return plot->GetCityAttributes().GetDistrict();
}

// Linux XP2 RVA 0x2a41770
GameCore::Player::ComponentID CityContainer::GetDistrict(const PlotCoord& location) const {
    const auto* plot = m_pkParent->GetPlot(location);
    if (!plot) return ms_kEmptyCityID;
    return plot->GetCityAttributes().GetDistrict();
}

// Linux XP2 RVA 0x2a417d0
const GameCore::Map::Plot::CityAttributes& CityContainer::GetCityAttributes(const PlotCoord& location) const {
    const auto* plot = m_pkParent->GetPlot(location);
    if (!plot) return ms_kEmptyCityAttributes;
    return plot->GetCityAttributes();
}

} // namespace GameCore::Map

namespace GameCore::Map {
CityContainer::~CityContainer() = default;
}
