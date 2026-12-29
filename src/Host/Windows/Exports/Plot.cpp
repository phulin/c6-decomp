#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Plot.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"

namespace GameCore::Exports {

static ::Data::TypedVariantVectorMap emptyProperties;

// Windows XP2 RVA 0x5a1090
const Interfaces::IPlot1::PropertyMap& Plot::GetCachedProperties() const {
    if (m_pkCachePlot) return m_pkCachePlot->GetCachedProperties();
    return emptyProperties;
}

const Interfaces::IPlot1::PropertyMap& Plot::GetCachedProperties(uint key) const {
    if (m_pkCachePlot) return m_pkCachePlot->GetCachedProperties(key);
    return emptyProperties;
}

GameCore::Player::CityID Plot::GetCityID() const {
    return (m_pkPlot ? m_pkPlot->GetCityAttributes() : m_pkCachePlot->GetCityAttributes()).GetOwningCity();
}

GameCore::Player::DistrictID Plot::GetDistrictID() const {
    return (m_pkPlot ? m_pkPlot->GetCityAttributes() : m_pkCachePlot->GetCityAttributes()).GetDistrict();
}

const Interfaces::IPlot1::PropertyMap& Plot::GetDynamicProperties() const {
    if (m_pkPlot) return m_pkPlot->GetDynamicProperties();
    return emptyProperties;
}

const Interfaces::IPlot1::PropertyMap& Plot::GetDynamicProperties(GameCore::Map::Properties::Types type) const {
    if (m_pkPlot) return m_pkPlot->GetDynamicProperties(type);
    return emptyProperties;
}

} // namespace GameCore::Exports
