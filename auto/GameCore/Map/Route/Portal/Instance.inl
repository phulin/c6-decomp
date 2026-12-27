#pragma once
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Map/Route/Portal/Instance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::Map::Route::Portal {
inline Instance::~Instance() = default;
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
