#include "GameCore/Cache/City/Citizens.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2710380
Citizens::Citizens(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2710390
void Citizens::Initialize(const GameCore::City::Citizens * pkCityCitizens, bool) {
    Update(pkCityCitizens, false, false);
}

// Linux XP2 RVA 0x27103a0
void Citizens::Update(const GameCore::City::Citizens * pkCityCitizens, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityCitizens, m_kValues);
    Fill(pkCityCitizens, m_kValues);
}

// Linux XP2 RVA 0x27103d0
void Citizens::Check(const GameCore::City::Citizens * pkCityCitizens, const GameCore::Cache::City::Citizens::Values &) {
    Values scratch;
    Fill(pkCityCitizens, scratch);
}

// Linux XP2 RVA 0x2710550
void Citizens::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEntry, bool) {
    m_kValues = kEntry.m_kValues;
}

// Linux XP2 RVA 0x2710600
int Citizens::GetPlotIndexWorkers(int iCityPlotIndex) const {
    if (iCityPlotIndex < 0 || iCityPlotIndex >= static_cast<int>(m_kValues.m_aiWorkingPlot.size())) return 0;
    return static_cast<int>(static_cast<unsigned>(m_kValues.m_aiWorkingPlot[iCityPlotIndex])
                            + m_kValues.m_aiForcedWorkingPlot[iCityPlotIndex]);
}

// Linux XP2 RVA 0x2710650
bool Citizens::IsFavoredYield(GameCore::YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_kValues.m_abFavoredYields.size() && m_kValues.m_abFavoredYields[index];
}

// Linux XP2 RVA 0x2710690
bool Citizens::IsDisfavoredYield(GameCore::YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_kValues.m_abDisfavoredYields.size() && m_kValues.m_abDisfavoredYields[index];
}

} // namespace GameCore::Cache::City
