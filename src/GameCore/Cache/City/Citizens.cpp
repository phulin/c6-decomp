#include "GameCore/Cache/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2710380
Citizens::Citizens(GameCore::Cache::City::Instance * pkParent) : m_pkParent(pkParent) {}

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
void Citizens::Check(const GameCore::City::Citizens * pkCityCitizens, const Citizens::Values &) {
    Values scratch;
    Fill(pkCityCitizens, scratch);
}

// Linux XP2 RVA 0x2710420
void Citizens::Fill(const GameCore::City::Citizens * pkCityCitizens, Citizens::Values & kValues) {
    const auto& plots = pkCityCitizens->plots;
    kValues.m_aiWorkingPlot.resize(plots.size());
    kValues.m_aiForcedWorkingPlot.resize(plots.size());
    for (std::size_t i = 0; i < plots.size(); ++i) {
        kValues.m_aiWorkingPlot.data()[i] = plots[i].ordinary;
        kValues.m_aiForcedWorkingPlot.data()[i] = plots[i].forced;
    }
    const auto& focus = pkCityCitizens->focus;
    kValues.m_abFavoredYields.resize(focus.size());
    kValues.m_abDisfavoredYields.resize(focus.size());
    for (std::size_t i = 0; i < focus.size(); ++i) {
        kValues.m_abFavoredYields.data()[i] = focus[i].favored;
        kValues.m_abDisfavoredYields.data()[i] = focus[i].disfavored;
    }
}

// Linux XP2 RVA 0x2710550
void Citizens::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEntry, bool) {
    m_kValues = kEntry.m_kValues;
}

// XP2 pending 0x27105a0
bool Citizens::IsPlotWorked(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27105a0: push   rax
    0x27105a1: call   1e410a0 <GameCore::Cache::City::Citizens::GetPlotWorkers(GameCore::PlotCoord const&) const@plt>
    0x27105a6: test   eax,eax
    0x27105a8: setg   al
    0x27105ab: pop    rcx
    0x27105ac: ret
    */
    xp2::unimplemented(0x27105a0);
}

// XP2 pending 0x27105b0
int Citizens::GetPlotWorkers(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x27105b0: push   r15
    0x27105b2: push   r14
    0x27105b4: push   rbx
    0x27105b5: sub    rsp,0x10
    0x27105b9: mov    r14,rsi
    0x27105bc: mov    rbx,rdi
    0x27105bf: mov    rsi,QWORD PTR [rbx]
    0x27105c2: test   rsi,rsi
    0x27105c5: je     27105eb
    0x27105c7: lea    r15,[rsp+0x8]
    0x27105cc: mov    rdi,r15
    0x27105cf: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27105d4: mov    rdi,r15
    0x27105d7: mov    rsi,r14
    0x27105da: call   1fafcc0 <GameCore::Cache::City::Manager::GetCityIndexFromPlot(GameCore::Player::ComponentID const&, GameCore::PlotCoord const&)@plt>
    0x27105df: mov    rdi,rbx
    0x27105e2: mov    esi,eax
    0x27105e4: call   1fa7f80 <GameCore::Cache::City::Citizens::GetPlotIndexWorkers(int) const@plt>
    0x27105e9: jmp    27105ed
    0x27105eb: xor    eax,eax
    0x27105ed: add    rsp,0x10
    0x27105f1: pop    rbx
    0x27105f2: pop    r14
    0x27105f4: pop    r15
    0x27105f6: ret
    */
    xp2::unimplemented(0x27105b0);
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
