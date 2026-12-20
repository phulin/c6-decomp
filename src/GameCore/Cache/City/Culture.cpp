#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Culture.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27153c0
Culture::Culture(GameCore::Cache::City::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27153d0
void Culture::Initialize(const GameCore::City::Culture * pkCityCulture, bool,
    const Simulation::BorderExpansion& border, const Simulation::Economic& economic) {
    Fill(pkCityCulture, m_kValues, border, economic);
}

// Linux XP2 RVA 0x27153e0
void Culture::Fill(const GameCore::City::Culture * pkCityCulture, GameCore::Cache::City::Culture::Values & kValues,
    const Simulation::BorderExpansion& border, const Simulation::Economic& economic) {
    auto& v = kValues.m_kVariants;
    v.m_iTurnsUntilExpansion = pkCityCulture->GetTurnsLeft(border, economic);
    v.m_xCultureYield.raw = pkCityCulture->GetCultureYield();
    v.m_xCurrentCulture.raw = pkCityCulture->GetCurrentCityCulture();
    v.m_iNextPlotCultureCost = pkCityCulture->GetCultureCostNextPlot(border, economic);
    const auto* tourism = pkCityCulture->GetCity().yields.value().great_work_source;
    v.m_iTourism = tourism ? tourism->GetTourism() : 0;
    v.m_iNextPlotToAcquire = pkCityCulture->GetNextPlot();
}

// Linux XP2 RVA 0x2715460
void Culture::Update(const GameCore::City::Culture * pkCityCulture, bool, bool bSyncCheck,
    const Simulation::BorderExpansion& border, const Simulation::Economic& economic) {
    if (bSyncCheck) Check(pkCityCulture, m_kValues, border, economic);
    Fill(pkCityCulture, m_kValues, border, economic);
}

// Linux XP2 RVA 0x2715490
void Culture::Check(const GameCore::City::Culture * pkCityCulture, const GameCore::Cache::City::Culture::Values &,
    const Simulation::BorderExpansion& border, const Simulation::Economic& economic) {
    Values scratch;
    Fill(pkCityCulture, scratch, border, economic);
}

// Linux XP2 RVA 0x27154c0
void Culture::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kCulture.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kCulture.m_kValues;
}

// Linux XP2 RVA 0x27154e0
GameCore::Cache::City::Instance * Culture::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x27154f0
int Culture::GetTurnsUntilExpansion() const {
    return m_kValues.m_kVariants.m_iTurnsUntilExpansion;
}

// Linux XP2 RVA 0x2715500
int Culture::GetNextPlotCultureCost() const {
    return m_kValues.m_kVariants.m_iNextPlotCultureCost;
}

// Linux XP2 RVA 0x2715510
int Culture::GetNextPlot() const {
    return m_kValues.m_kVariants.m_iNextPlotToAcquire;
}

// Linux XP2 RVA 0x2715520
FixedPointT<8> Culture::GetCurrentCulture() const {
    return m_kValues.m_kVariants.m_xCurrentCulture;
}

// Linux XP2 RVA 0x2715540
FixedPointT<8> Culture::GetCultureYield() const {
    return m_kValues.m_kVariants.m_xCultureYield;
}

// Linux XP2 RVA 0x2715560
int Culture::GetTourism() const {
    return m_kValues.m_kVariants.m_iTourism;
}

// Linux XP2 RVA 0x2715570
Culture::Values::Values() = default;

} // namespace GameCore::Cache::City
