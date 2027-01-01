#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a415f0
CityContainer::CityContainer(GameCore::Map::IInstance * parent)
    : m_pkParent(parent) {
    m_uiWidth = 0;
    m_uiHeight = 0;
}

CityContainer::~CityContainer() = default;

} // namespace GameCore::Map

void GameCore::Map::CityContainer::Uninitialize() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a41610
void CityContainer::Initialize(uint width, uint height) {
    m_uiWidth = width;
    m_uiHeight = height;
}

static const GameCore::Player::ComponentID ms_kEmptyCityID;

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
    if (plot) return plot->GetCityAttributes().GetDistrict();
    return ms_kEmptyCityID;
}

// Linux XP2 RVA 0x2a41770
GameCore::Player::ComponentID CityContainer::GetDistrict(const PlotCoord& location) const {
    const auto* plot = m_pkParent->GetPlot(location);
    if (plot) return plot->GetCityAttributes().GetDistrict();
    return ms_kEmptyCityID;
}

static const GameCore::Map::Plot::CityAttributes ms_kEmptyCityAttributes;

// Linux XP2 RVA 0x2a417d0
const GameCore::Map::Plot::CityAttributes& CityContainer::GetCityAttributes(const PlotCoord& location) const {
    const auto* plot = m_pkParent->GetPlot(location);
    if (plot) return plot->GetCityAttributes();
    return ms_kEmptyCityAttributes;
}

// Linux XP2 RVA 0x2a41800
void CityContainer::AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {}

// Linux XP2 RVA 0x2a41810
void CityContainer::RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2a41820
void GameCore::Map::CityContainer::Clear() {
}
