#include "GameCore/Map/Route/Portal/Instance.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "au/GameCore/Map/Route/Portal/Instance.cpp.h"

namespace GameCore::Map::Route::Portal {



} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map {





} // namespace GameCore::Map

namespace GameCore::Map {







// Linux XP2 RVA 0x2bcf400
bool Route::Portal::Instance::HasExitAt(int iExitPlotIndex) const {
    for (int index : m_aExitPlots) if (index == iExitPlotIndex) return true;
    return false;
}

// Linux XP2 RVA 0x2bcf450
bool Route::Portal::Instance::HasExitAt(int iX, int iY) const {
    return HasExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

// Linux XP2 RVA 0x2bcf480
bool Route::Portal::Instance::HasExitAt(const GameCore::PlotCoord & kLocation) const {
    return HasExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}



// Linux XP2 RVA 0x2bcf4b0
GameCore::PlotCoord Route::Portal::Instance::GetExitPlotLocation(uint uiIndex) const {
    if (uiIndex < m_aExitPlots.size()) return Map::GetInstance().GetPlotXY(m_aExitPlots[uiIndex]);
    return PlotCoord();
}



// Linux XP2 RVA 0x2bcf570
void Route::Portal::Instance::AddExitAt(int iExitPlotIndex) {
    if (iExitPlotIndex < 0) return;
    for (int index : m_aExitPlots) if (index == iExitPlotIndex) return;
    Route::Portal::Instance::ExitPlotVector::base_type & exitPlots = m_aExitPlots;
    exitPlots.push_back(iExitPlotIndex);
}

// Linux XP2 RVA 0x2bcf5d0
void Route::Portal::Instance::AddExitAt(int iX, int iY) {
    AddExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

// Linux XP2 RVA 0x2bcf600
void Route::Portal::Instance::AddExitAt(const GameCore::PlotCoord & kLocation) {
    AddExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}







// Linux XP2 RVA 0x2bcf6e0
bool Route::Portal::Instance::AddSourceAt(int iSourcePlot) {
    if (iSourcePlot == -1) return false;
    const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
    if (it != m_aSourcePlots.end()) return false;
    Route::Portal::Instance::SourcePlotVector::base_type & sourcePlots = m_aSourcePlots;
    sourcePlots.push_back(iSourcePlot);
    return true;
}

// Linux XP2 RVA 0x2bcf750
bool Route::Portal::Instance::AddSourceAt(int iX, int iY) {
    return AddSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

// Linux XP2 RVA 0x2bcf790
bool Route::Portal::Instance::AddSourceAt(const GameCore::PlotCoord & kLocation) {
    return AddSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2bcf7d0
bool Route::Portal::Instance::RemoveSourceAt(int iSourcePlot) {
    if (iSourcePlot == -1) return false;
    const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
    if (it == m_aSourcePlots.end()) return false;
    m_aSourcePlots.erase(it);
    return true;
}

// Linux XP2 RVA 0x2bcf830
bool Route::Portal::Instance::RemoveSourceAt(int iX, int iY) {
    return RemoveSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

// Linux XP2 RVA 0x2bcf870
bool Route::Portal::Instance::RemoveSourceAt(const GameCore::PlotCoord & kLocation) {
    return RemoveSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}







} // namespace GameCore::Map
