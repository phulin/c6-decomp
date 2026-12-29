#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Cache::City {
inline int Citizens::GetPlotIndexWorkers(int iCityPlotIndex) const {
    if (iCityPlotIndex < 0 || iCityPlotIndex >= static_cast<int>(m_kValues.m_aiWorkingPlot.size())) return 0;
    return static_cast<int>(static_cast<unsigned>(m_kValues.m_aiWorkingPlot[iCityPlotIndex])
                            + m_kValues.m_aiForcedWorkingPlot[iCityPlotIndex]);
}
}
namespace GameCore::Cache::City {
inline int Citizens::GetPlotWorkers(const GameCore::PlotCoord & kPlot) const {
    if (m_pkParent) return GetPlotIndexWorkers(Manager::GetCityIndexFromPlot(m_pkParent->GetComponentID(), kPlot));
    return 0;
}
}
