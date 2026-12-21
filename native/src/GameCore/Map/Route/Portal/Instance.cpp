#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bd1110
// Linux XP2 RVA 0x2bd1140
Instance::~Instance() = default;

} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd0fe0
int Route::Portal::Instance::GetEntrancePlotIndex() const {
    return m_iEntrancePlotIndex;
}

// Linux XP2 RVA 0x2bcf3e0
const GameCore::Map::Plot::Instance * Route::Portal::Instance::GetEntrancePlot() const {
    return Map::GetInstance().GetPlot(m_iEntrancePlotIndex);
}

// Linux XP2 RVA 0x294af30
uint Route::Portal::Instance::GetExitCount() const {
    return m_aExitPlots.size();
}

// Linux XP2 RVA 0x26b1140
const GameCore::Map::Route::Portal::Instance::SourcePlotVector & Route::Portal::Instance::GetSourcePlots() const {
    return m_aSourcePlots;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd11d0
Route::Portal::Instance::Instance() : m_iEntrancePlotIndex(0) {}

// Linux XP2 RVA 0x2bcf3a0
void Route::Portal::Instance::Initialize(int iEntrancePlotIndex) {
    m_iEntrancePlotIndex = iEntrancePlotIndex;
    m_aSourcePlots.clear();
}

// Linux XP2 RVA 0x2bcf3b0
GameCore::PlotCoord Route::Portal::Instance::GetEntrancePlotLocation() const {
    return Map::GetInstance().GetPlotXY(m_iEntrancePlotIndex);
}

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

// Linux XP2 RVA 0x2ccab90
int Route::Portal::Instance::GetExitPlotIndex(uint uiExitIndex) const {
    return m_aExitPlots[uiExitIndex];
}

// Linux XP2 RVA 0x2bcf4b0
GameCore::PlotCoord Route::Portal::Instance::GetExitPlotLocation(uint uiIndex) const {
    if (uiIndex >= m_aExitPlots.size()) return PlotCoord();
    return Map::GetInstance().GetPlotXY(m_aExitPlots[uiIndex]);
}

// Linux XP2 RVA 0x2bcf510
const GameCore::Map::Plot::Instance * Route::Portal::Instance::GetExitPlot(uint uiExitIndex) const {
    if (uiExitIndex >= m_aExitPlots.size()) return nullptr;
    return Map::GetInstance().GetPlot(m_aExitPlots[uiExitIndex]);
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

// Linux XP2 RVA 0x2bcf630
void Route::Portal::Instance::RemoveExitAt(int iExitPlotIndex) {
    for (auto it = m_aExitPlots.begin(); it != m_aExitPlots.end(); ++it) {
        if (*it != iExitPlotIndex) continue;
        m_aExitPlots.erase(it);
        return;
    }
}

// Linux XP2 RVA 0x2bcf680
void Route::Portal::Instance::RemoveExitAt(int iX, int iY) {
    RemoveExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

// Linux XP2 RVA 0x2bcf6b0
void Route::Portal::Instance::RemoveExitAt(const GameCore::PlotCoord & kLocation) {
    RemoveExitAt(Map::GetInstance().GetPlotIndex(kLocation));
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

// Linux XP2 RVA 0x2bcf8b0
bool Route::Portal::Instance::HasSourceAt(int iSourcePlot) const {
    return std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot) != m_aSourcePlots.end();
}

// Linux XP2 RVA 0x2bcf900
bool Route::Portal::Instance::HasSourceAt(int iX, int iY) const {
    return HasSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}

// Linux XP2 RVA 0x2bcf930
bool Route::Portal::Instance::HasSourceAt(const GameCore::PlotCoord & kLocation) const {
    return HasSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}

} // namespace GameCore::Map
