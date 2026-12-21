#include "Types/SparseVector.inl"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/CityAttributeCache.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYields.hpp"

namespace GameCore::Map {

static CityAttributeCache ms_kCityAttributeCache;

// Linux XP2 RVA 0x2a41890
const GameEffects::PlotYieldData* CityPlots::GetPlotYieldData(int index) const {
    const auto* plot = m_pkParent->GetPlot(index);
    if (!plot) return nullptr;
    auto* game = Context::Globals::GetGame();
    if (!game->GetGameEffects()) return nullptr;
    const auto& yields = game->GetGameEffects()->GetPlotYields();
    const auto handle = plot->GetCityAttributes().GetPlotYieldEffect();
    return handle ? yields.GetPlotYields(handle) : nullptr;
}

// Linux XP2 RVA 0x2a41900
void CityPlots::RestorePlotYieldData() {
    auto& yields = Context::Globals::GetGame()->GetGameEffects()->GetPlotYields();
    const int count = m_pkParent->GetPlotCount();
    for (int i = 0; i < count; ++i) {
        const auto* plot = m_pkParent->GetPlot(i);
        if (!plot) continue;
        const auto id = plot->GetCityAttributes().GetWorkingCity();
        if (!id.IsValid()) continue;
        const auto* city = Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
        if (!city) continue;
        const auto handle = yields.AddPlotYields(plot, city, ImprovementTypes::NO_IMPROVEMENT);
        m_pkParent->EditPlot(i)->EditCityAttributes().SetPlotYieldEffect(handle);
    }
}

// Linux XP2 RVA 0x2a41bb0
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

// Linux XP2 RVA 0x2a41c30
void CityPlots::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    for (int i = 0; i < m_pkParent->GetPlotCount(); ++i)
        m_pkParent->EditPlotUnchecked(i)->ClearCityAttributes();
    ms_kCityAttributeCache.clear();
}

// Linux XP2 RVA 0x2a41da0
City::Instance* CityPlots::EditWorkingCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetWorkingCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}

// Linux XP2 RVA 0x2a42040
City::Instance* CityPlots::EditPurchasedByCity(PlotCoord location) {
    const auto* plot = m_pkParent->GetPlot(location.x, location.y);
    if (!plot) return nullptr;
    const auto id = plot->GetCityAttributes().GetOwningCity();
    if (!id.IsValid()) return nullptr;
    return Context::Globals::GetPlayer(id.GetOwner()).GetCities().Find(id.GetID());
}

// Linux XP2 RVA 0x2a42370
void CityPlots::Clear(int x, int) {
    if (auto* plot = m_pkParent->EditPlot(x, x))
        plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
}

// Linux XP2 RVA 0x2a423a0
void CityPlots::Clear(const CityPlotArray& plots) {
    for (auto it = plots.begin(); it != plots.end(); ++it)
        if (auto* plot = m_pkParent->EditPlot(*it))
            plot->SetOwner(PlayerTypes::NO_PLAYER, ~0u);
}

} // namespace GameCore::Map
