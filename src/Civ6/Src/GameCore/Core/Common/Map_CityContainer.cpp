#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "au/GameCore/Map/CityContainer.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a415f0
CityContainer::CityContainer(GameCore::Map::IInstance * parent)
    : m_pkParent(parent) {
    m_uiWidth = 0;
    m_uiHeight = 0;
}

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
    if (plot) return plot->GetCityAttributes();
    return ms_kEmptyCityAttributes;
}

} // namespace GameCore::Map

namespace GameCore::Map {

CityContainer::~CityContainer() = default;

} // namespace GameCore::Map

void GameCore::Map::CityContainer::Uninitialize() {
}
