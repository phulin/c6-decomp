#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "GameCore/City/CityHexspace.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/City/Citizens.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2870f60
const GameCore::City::Instance & Citizens::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x286ed70
void Citizens::AssignCitizens() {
    ReallocateCitizens();
}

// Linux XP2 RVA 0x289c470
int Citizens::GetNumUnassignedCitizens() const {
    return m_iNumUnassignedCitizens;
}

// Linux XP2 RVA 0x286fb30
void Citizens::ChangeNumCitizens(int change) {
    m_iNumUnassignedCitizens += change;
    if (m_iNumUnassignedCitizens < 0)
        ReallocateCitizens();
    else
        TryAssignAllWorkers(true);
}

// Linux XP2 RVA 0x286eb20
Citizens::~Citizens() = default;

// Linux XP2 RVA 0x286f3e0
bool Citizens::IsPlotWorked(const GameCore::PlotCoord & kLocation) const {
    return GetPlotWorkers(kLocation) > 0;
}

// Linux XP2 RVA 0x286f440
bool Citizens::IsPlotWorked(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotWorkers(pPlot) > 0;
}

// Linux XP2 RVA 0x286f3f0
int Citizens::GetPlotWorkers(const GameCore::PlotCoord & kLocation) const {
    return GetPlotIndexWorkers(CityHexspace::GetCityIndexFromPlot(m_pCity.get(), kLocation));
}

// Linux XP2 RVA 0x286f450
int Citizens::GetPlotWorkers(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotIndexWorkers(CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot));
}

// Linux XP2 RVA 0x286f4d0
bool Citizens::IsPlotForceWorked(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotForcedWorkers(pPlot) > 0;
}

// Linux XP2 RVA 0x286fb50
bool Citizens::CanWork(const GameCore::Map::Plot::Instance * pPlot) const {
    return pPlot && GetPlotWorkerCapacity(pPlot) != 0;
}

// Linux XP2 RVA 0x286ebc0
void Citizens::DoFoundCity() {
    if (auto* center = CityHexspace::EditPlotFromCityIndex(m_pCity.get(), 0)) {
        AssignCitizenToWorkPlot(center, false, true);
        ReallocateCitizens();
    }
}

// Linux XP2 RVA 0x286f480
int Citizens::GetPlotIndexWorkers(int iCityPlotIndex) const {
    if (iCityPlotIndex < 0 || iCityPlotIndex >= int(m_aiWorkingPlot.size())) return 0;
    return m_aiWorkingPlot[iCityPlotIndex] + m_aiForcedWorkingPlot[iCityPlotIndex];
}

} // namespace GameCore::City
