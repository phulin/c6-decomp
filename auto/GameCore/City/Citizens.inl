#pragma once
#include "GameCore/City/Citizens.hpp"
namespace GameCore::City {
inline int Citizens::GetNumUnassignedCitizens() const {
    return m_iNumUnassignedCitizens;
}
}
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/City/CityHexspace.hpp"
namespace GameCore::City {
inline const GameCore::City::Instance & Citizens::GetCity() const {
    return *m_pCity;
}
}
namespace GameCore::City {
inline void Citizens::AssignCitizenToWorkPlot(const GameCore::Map::Plot::Instance* pPlot,
    bool bUseUnassignedPool, bool sendEvents) {
    const int index = CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot);
    if (index < 0 || index >= static_cast<int>(CityHexspace::GetNumPlots())) return;
    if (bUseUnassignedPool && m_aiWorkingPlot[index] >= static_cast<int>(GetPlotWorkerCapacity(pPlot))) return;
    const int previousWorkers = GetPlotIndexWorkers(index);
    ++m_aiWorkingPlot[index];
    if (index != 0) {
        ++m_iNumCitizensWorkingPlots;
        if (bUseUnassignedPool) --m_iNumUnassignedCitizens;
    }
    if (sendEvents) SendPlotIndexWorkerChange(index, previousWorkers);
}
}
namespace GameCore::City {
inline bool Citizens::IsPlotForceWorked(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotForcedWorkers(pPlot) > 0;
}
}
#include "GameCore/PlotCoord.hpp"
namespace GameCore::City {
inline bool Citizens::IsPlotWorked(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotWorkers(pPlot) > 0;
}
}
namespace GameCore::City {
inline int Citizens::GetPlotWorkers(const GameCore::PlotCoord & kLocation) const {
    return GetPlotIndexWorkers(CityHexspace::GetCityIndexFromPlot(m_pCity.get(), kLocation));
}
}
