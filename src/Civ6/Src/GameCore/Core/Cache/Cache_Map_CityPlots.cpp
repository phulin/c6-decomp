#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.parts/CityAttributeCache.hpp"
#include "CivTech/Libs/Types/Types_SparseVector.parts/SparseVector.inl"
#include "au/GameCore/Cache/Map/CityPlots.cpp.h"

namespace GameCore::Cache::Map {

static GameCore::Map::CityAttributeCache ms_kCityAttributeCache;

// Linux XP2 RVA 0x27bb230
CityPlots::CityPlots(GameCore::Cache::Map::Instance * pkParent)
    : m_Initialized(false), m_kEmpty(), m_pkParent(pkParent) {
    ms_kCityAttributeCache.Reserve(0x100);
}

// Linux XP2 RVA 0x27bb280
bool CityPlots::Initialize() {
    if (!m_Initialized) {
        ms_kCityAttributeCache.clear();
        ms_kCityAttributeCache.Alloc();
        for (int i = 0; i < m_pkParent->GetPlotCount(); ++i)
            m_pkParent->EditPlotUnchecked(i)->InitializeCityAttributes();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x27bb300
void CityPlots::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    for (int i = 0; i < m_pkParent->GetPlotCount(); ++i)
        m_pkParent->EditPlotUnchecked(i)->ClearCityAttributes();
    ms_kCityAttributeCache.destroy();
}

// Linux XP2 RVA 0x27bb3f0
GameCore::Player::CityID CityPlots::GetWorkingCityID(const GameCore::PlotCoord & kLocation) const {
    const auto* plot = m_pkParent->GetPlot(kLocation.x, kLocation.y);
    if (plot) return plot->GetCityAttributes().GetWorkingCity();
    return m_kEmpty;
}

// Linux XP2 RVA 0x27bb4c0
GameCore::Player::CityID CityPlots::GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const {
    const auto* plot = m_pkParent->GetPlot(kLocation.x, kLocation.y);
    if (plot) return plot->GetCityAttributes().GetOwningCity();
    return m_kEmpty;
}

// Linux XP2 RVA 0x27bb510
uint CityPlots::GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Cache::Map::CityPlotArray & kOutput) const {
    int i = m_pkParent->GetPlotCount() - 1;
    for (; i != -1; --i) {
        const auto* plot = m_pkParent->GetPlotUnchecked(i);
        if (plot->GetCityAttributes().GetOwningCity() == kID) kOutput.push_back(i);
    }
    return kOutput.size();
}

// Linux XP2 RVA 0x27bb5b0
const GameCore::Cache::Map::Plot::CityAttributes & CityPlots::GetAttributes(uint uiIndex) {
    const unsigned int index = ms_kCityAttributeCache.is_element_valid(uiIndex) ? uiIndex : 0;
    return ms_kCityAttributeCache[index].data;
}

// Linux XP2 RVA 0x27bb5f0
GameCore::Cache::Map::Plot::CityAttributes & CityPlots::EditAttributes(uint uiIndex) {
    if (!ms_kCityAttributeCache.is_element_valid(uiIndex))
        uiIndex = ms_kCityAttributeCache.Alloc();
    return ms_kCityAttributeCache[uiIndex].data;
}

// Linux XP2 RVA 0x27bb630
uint CityPlots::AllocateAttributes() {
    return ms_kCityAttributeCache.Alloc();
}

// Linux XP2 RVA 0x27bb640
void CityPlots::DeallocateAttributes(uint uiIndex) {
    if (uiIndex && ms_kCityAttributeCache.is_element_valid(uiIndex)) {
        (void)ms_kCityAttributeCache[uiIndex];
        ms_kCityAttributeCache.Free(uiIndex);
    }
}

} // namespace GameCore::Cache::Map

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27bb440
const GameCore::Cache::City::Instance * CityPlots::GetPurchasedByCity(const GameCore::PlotCoord & kLocation) const {
    auto* plot = m_pkParent->GetPlot(kLocation.x, kLocation.y);
    if (plot) {
        auto owningCity = plot->GetCityAttributes().GetOwningCity();
        if (owningCity.IsValid()) {
            auto& cities = GameCore::Cache::Context::GetPlayer(owningCity.GetOwner()).GetCities();
            return cities.Find(owningCity.GetID());
        }
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27bb370
const GameCore::Cache::City::Instance * CityPlots::GetWorkingCity(const GameCore::PlotCoord & kLocation) const {
    auto* plot = m_pkParent->GetPlot(kLocation.x, kLocation.y);
    if (plot) {
        auto workingCity = plot->GetCityAttributes().GetWorkingCity();
        if (workingCity.IsValid()) {
            auto& cities = GameCore::Cache::Context::GetPlayer(workingCity.GetOwner()).GetCities();
            return cities.Find(workingCity.GetID());
        }
        return nullptr;
    }
    return nullptr;
}

} // namespace GameCore::Cache::Map
