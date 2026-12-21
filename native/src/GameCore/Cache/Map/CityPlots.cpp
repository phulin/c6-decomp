#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27bb270
CityPlots::~CityPlots() = default;

// Linux XP2 RVA 0x27bb3f0
GameCore::Player::CityID CityPlots::GetWorkingCityID(const GameCore::PlotCoord & kLocation) const {
    const auto* plot = m_pkParent->GetPlot(kLocation.x, kLocation.y);
    return plot ? plot->GetCityAttributes().GetWorkingCity() : m_kEmpty;
}

// Linux XP2 RVA 0x27bb4c0
GameCore::Player::CityID CityPlots::GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const {
    const auto* plot = m_pkParent->GetPlot(kLocation.x, kLocation.y);
    return plot ? plot->GetCityAttributes().GetOwningCity() : m_kEmpty;
}

// Linux XP2 RVA 0x27bb510
uint CityPlots::GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Cache::Map::CityPlotArray & kOutput) const {
    for (int i = static_cast<int>(m_pkParent->GetPlotCount()) - 1; i >= 0; --i) {
        const auto* plot = m_pkParent->GetPlotUnchecked(i);
        if (plot->GetCityAttributes().GetOwningCity() == kID) kOutput.push_back(i);
    }
    return kOutput.size();
}

} // namespace GameCore::Cache::Map
