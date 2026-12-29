#include "GameCore/Exports/Plot.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "auto/GameCore/Map/Plot/CityAttributes.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/Player/CityID.inl"
#include "auto/GameCore/Player/DistrictID.inl"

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
