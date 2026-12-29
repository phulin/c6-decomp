#pragma once
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Map::Route::Portal {
}
namespace GameCore::Map {
inline uint Route::Portal::Instance::GetExitCount() const {
    return m_aExitPlots.size();
}
}
namespace GameCore::Map {
inline Route::Portal::Instance::Instance() : m_iEntrancePlotIndex(0) {}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::Initialize(int iEntrancePlotIndex) {
    m_iEntrancePlotIndex = iEntrancePlotIndex;
    m_aSourcePlots.clear();
}
}
namespace GameCore::Map {
inline GameCore::PlotCoord Route::Portal::Instance::GetEntrancePlotLocation() const {
    return Map::GetInstance().GetPlotXY(m_iEntrancePlotIndex);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Plot::Instance * Route::Portal::Instance::GetEntrancePlot() const {
    return Map::GetInstance().GetPlot(m_iEntrancePlotIndex);
}
}
namespace GameCore::Map {
inline int Route::Portal::Instance::GetExitPlotIndex(uint uiExitIndex) const {
    return m_aExitPlots[uiExitIndex];
}
}
namespace GameCore::Map {
inline const GameCore::Map::Plot::Instance * Route::Portal::Instance::GetExitPlot(uint uiExitIndex) const {
    if (uiExitIndex >= m_aExitPlots.size()) return nullptr;
    return Map::GetInstance().GetPlot(m_aExitPlots[uiExitIndex]);
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::RemoveExitAt(int iExitPlotIndex) {
    for (auto it = m_aExitPlots.begin(); it != m_aExitPlots.end(); ++it) {
        if (*it != iExitPlotIndex) continue;
        m_aExitPlots.erase(it);
        return;
    }
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::RemoveExitAt(int iX, int iY) {
    RemoveExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::RemoveExitAt(const GameCore::PlotCoord & kLocation) {
    RemoveExitAt(Map::GetInstance().GetPlotIndex(kLocation));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::HasSourceAt(int iSourcePlot) const {
    return std::find(m_aSourcePlots.begin(), m_aSourcePlots.end(), iSourcePlot) != m_aSourcePlots.end();
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::HasSourceAt(int iX, int iY) const {
    return HasSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::HasSourceAt(const GameCore::PlotCoord & kLocation) const {
    return HasSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::HasExitAt(int iX, int iY) const {
    return HasExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::AddExitAt(int iExitPlotIndex) {
    if (iExitPlotIndex < 0) return;
    for (int index : m_aExitPlots) if (index == iExitPlotIndex) return;
    Route::Portal::Instance::ExitPlotVector::base_type & exitPlots = m_aExitPlots;
    exitPlots.push_back(iExitPlotIndex);
}
}
namespace GameCore::Map {
inline void Route::Portal::Instance::AddExitAt(int iX, int iY) {
    AddExitAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::AddSourceAt(int iX, int iY) {
    return AddSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::AddSourceAt(const GameCore::PlotCoord & kLocation) {
    return AddSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::RemoveSourceAt(int iX, int iY) {
    return RemoveSourceAt(Map::GetInstance().GetPlotIndex(iX, iY));
}
}
namespace GameCore::Map {
inline bool Route::Portal::Instance::RemoveSourceAt(const GameCore::PlotCoord & kLocation) {
    return RemoveSourceAt(Map::GetInstance().GetPlotIndex(kLocation));
}
}
