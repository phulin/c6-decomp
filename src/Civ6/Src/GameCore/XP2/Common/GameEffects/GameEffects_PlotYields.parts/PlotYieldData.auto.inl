#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
}
namespace GameEffects {
inline GameCore::PlotCoord PlotYieldData::GetPlotLocation() const {
    return m_pPlot ? m_pPlot->GetLocation() : GameCore::PlotCoord{};
}
}
