#include "FixedPointT.inl"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "au/GameCore/Cache/City/Culture.cpp.h"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27153c0
Culture::Culture(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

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

// Linux XP2 RVA 0x2715560
int Culture::GetTourism() const {
    return m_kValues.m_kVariants.m_iTourism;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27153d0
void Culture::Initialize(const GameCore::City::Culture * pkCityCulture, bool bInitailizeChildObjects) {
    Fill(pkCityCulture, m_kValues);
}

// Linux XP2 RVA 0x2715460
void Culture::Update(const GameCore::City::Culture * pkCityCulture, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityCulture, m_kValues);
    Fill(pkCityCulture, m_kValues);
}

// Linux XP2 RVA 0x2715520
GameCore::FixedPoint Culture::GetCurrentCulture() const {
    return m_kValues.m_kVariants.m_xCurrentCulture;
}

// Linux XP2 RVA 0x2715540
GameCore::FixedPoint Culture::GetCultureYield() const {
    return m_kValues.m_kVariants.m_xCultureYield;
}

// Linux XP2 RVA 0x2715490
void Culture::Check(const GameCore::City::Culture * pkCityCulture, const GameCore::Cache::City::Culture::Values & kValues) {
    Values scratch;
    Fill(pkCityCulture, scratch);
}

// Linux XP2 RVA 0x27153e0
void Culture::Fill(const GameCore::City::Culture * pkCityCulture, GameCore::Cache::City::Culture::Values & kValues) {
    auto& v = kValues.m_kVariants;
    v.m_iTurnsUntilExpansion = pkCityCulture->GetTurnsLeft();
    v.m_xCultureYield = pkCityCulture->GetCultureYield();
    v.m_xCurrentCulture = pkCityCulture->GetCurrentCityCulture();
    v.m_iNextPlotCultureCost = pkCityCulture->GetCultureCostNextPlot();
    v.m_iTourism = pkCityCulture->GetTourism();
    v.m_iNextPlotToAcquire = pkCityCulture->GetNextPlot();
}

} // namespace GameCore::Cache::City
