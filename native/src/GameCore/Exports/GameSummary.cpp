#include "GameCore/Exports/GameSummary.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88e60
GameSummary::GameSummary(GameCore::GameSummary::Instance * pkGameSummary)
    : m_pkGameSummary(pkGameSummary), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88f00
void GameSummary::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c891c0
unsigned int GameSummary::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c891d0
unsigned int GameSummary::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
