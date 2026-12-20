#include "GameCore/Exports/GameCapabilities.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b1e0
GameCapabilities::GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities)
    : m_pkGameCapabilities(pkGameCapabilities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x293b280
void GameCapabilities::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x293b330
unsigned int GameCapabilities::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x293b340
unsigned int GameCapabilities::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
