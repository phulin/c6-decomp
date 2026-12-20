#include "GameCore/Map/Feature/NaturalWonderVolcano.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2dd9a80
bool GameCore::Map::Feature::NaturalWonderVolcano::IsNaturalWonder() const {
    return true;
}

// Linux XP2 RVA 0x2dd9a90
bool GameCore::Map::Feature::NaturalWonderVolcano::IsActive() const {
    return true;
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd26e0
int NaturalWonderVolcano::GetEruptions(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aEruptions)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd29e0
bool NaturalWonderVolcano::IsErupting(RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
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
