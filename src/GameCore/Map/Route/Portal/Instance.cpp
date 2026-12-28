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



// Linux XP2 RVA 0x2bcf480
bool Route::Portal::Instance::HasExitAt(const GameCore::PlotCoord & kLocation) const {
    return HasExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}



// Linux XP2 RVA 0x2bcf4b0
GameCore::PlotCoord Route::Portal::Instance::GetExitPlotLocation(uint uiIndex) const {
    if (uiIndex < m_aExitPlots.size()) return Map::GetInstance().GetPlotXY(m_aExitPlots[uiIndex]);
    return PlotCoord();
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





// Linux XP2 RVA 0x2bcf7d0
bool Route::Portal::Instance::RemoveSourceAt(int iSourcePlot) {
    if (iSourcePlot == -1) return false;
    const auto it = std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot);
    if (it == m_aSourcePlots.end()) return false;
    m_aSourcePlots.erase(it);
    return true;
}











} // namespace GameCore::Map
