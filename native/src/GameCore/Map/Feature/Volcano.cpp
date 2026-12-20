#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2dd9a40
bool GameCore::Map::Feature::Volcano::IsNaturalWonder() const {
    return false;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd9a50
bool Feature::Volcano::IsActive() const {
    return m_iTurnActive > 0;
}

// Linux XP2 RVA 0x2a13670
const GameCore::Map::Feature::PlotIndexVector & Feature::Volcano::GetAffectedPlots() const {
    return m_affectedPlots;
}

// Linux XP2 RVA 0x2dd9610
const eastl::vector<FixedPointT<8>, eastl::allocator> & Feature::Volcano::GetEruptionPeriods() const {
    return m_eruptionPeriodsBySeverity;
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2150
int Volcano::GetEruptions(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aEruptions)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd2670
bool Volcano::IsErupting(RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (m_aEruptions.empty()) return false;
    const int turn = Game::GetInstance().GetCurrentGameTurn();
    const auto& event = m_aEruptions.back();
    const int end = static_cast<int>(static_cast<uint>(event.m_iTurn) + event.m_iDuration);
    if (end <= turn) return false;
    if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
    if (piRemainingTurns) *piRemainingTurns = static_cast<int>(static_cast<uint>(end) - turn);
    return true;
}

} // namespace GameCore::Map::Feature
