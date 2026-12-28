#pragma once
#include "GameCore/Cache/City/Citizens.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "Types/Vector.inl"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/PlotCoord.hpp"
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
