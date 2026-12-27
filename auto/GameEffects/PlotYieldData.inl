#pragma once
#include "GameEffects/PlotYieldData.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameEffects {
inline GameCore::ImprovementTypes PlotYieldData::GetImprovementOverride() const { return m_eImprovementOverride; }
}
namespace GameEffects {
inline const GameCore::Map::Plot::Instance * PlotYieldData::GetPlot() const { return m_pPlot; }
}
namespace GameEffects {
inline PlotYieldData::PlotYieldData(const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance * city, GameCore::ImprovementTypes improvement)
    : m_pCity(city), m_pPlot(plot), m_eImprovementOverride(improvement) {}
}
namespace GameEffects {
inline PlotIndex PlotYieldData::GetPlotIndex() const {
    return m_pPlot ? m_pPlot->GetIndex() : -1;
}
}
namespace GameEffects {
inline PlotYieldData::~PlotYieldData() = default;
}
namespace GameEffects {
inline GameCore::PlotCoord PlotYieldData::GetPlotLocation() const {
    return m_pPlot ? m_pPlot->GetLocation() : GameCore::PlotCoord{};
}
}
