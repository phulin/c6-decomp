#include <cstring>
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/Cache/City/Citizens.cpp.h"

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
    m_kValues.m_aiWorkingPlot = kEntry.m_kValues.m_aiWorkingPlot;
    m_kValues.m_aiForcedWorkingPlot = kEntry.m_kValues.m_aiForcedWorkingPlot;
    m_kValues.m_abFavoredYields = kEntry.m_kValues.m_abFavoredYields;
    m_kValues.m_abDisfavoredYields = kEntry.m_kValues.m_abDisfavoredYields;
}

// Linux XP2 RVA 0x2710650
bool Citizens::IsFavoredYield(GameCore::YieldTypes yield) const {
    const int index = static_cast<int>(yield);
    if (index < static_cast<int>(m_kValues.m_abFavoredYields.size())) return m_kValues.m_abFavoredYields[index];
    return false;
}

// Linux XP2 RVA 0x2710690
bool Citizens::IsDisfavoredYield(GameCore::YieldTypes yield) const {
    const int index = static_cast<int>(yield);
    if (index < static_cast<int>(m_kValues.m_abDisfavoredYields.size())) return m_kValues.m_abDisfavoredYields[index];
    return false;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2710420
void Citizens::Fill(const GameCore::City::Citizens* source, Values& values) {
    const uint working = source->m_aiWorkingPlot.size();
    const uint forced = source->m_aiForcedWorkingPlot.size();
    values.m_aiWorkingPlot.resize(working);
    values.m_aiForcedWorkingPlot.resize(forced);
    std::memcpy(values.m_aiWorkingPlot.data(), source->m_aiWorkingPlot.data(), working * sizeof(int));
    std::memcpy(values.m_aiForcedWorkingPlot.data(), source->m_aiForcedWorkingPlot.data(), forced * sizeof(int));

    const uint yields = source->m_favoredYields.size();
    values.m_abFavoredYields.resize(yields);
    values.m_abDisfavoredYields.resize(yields);
    std::memcpy(values.m_abFavoredYields.data(), source->m_favoredYields.data(), yields);
    std::memcpy(values.m_abDisfavoredYields.data(), source->m_disfavoredYields.data(), yields);
}

// Linux XP2 RVA 0x27105a0
bool Citizens::IsPlotWorked(const GameCore::PlotCoord & kPlot) const { return GetPlotWorkers(kPlot) > 0; }

} // namespace GameCore::Cache::City
