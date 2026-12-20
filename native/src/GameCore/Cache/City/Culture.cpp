#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"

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
