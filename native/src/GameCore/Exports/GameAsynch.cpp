#include "GameCore/Exports/GameAsynch.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86bd0
GameAsynch::GameAsynch(GameCore::Game::Instance * pkGame)
    : m_pkGame(pkGame), m_pkCacheGame(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86c10
GameAsynch::GameAsynch(const GameCore::Cache::Game::Instance * pkGame)
    : m_pkGame(nullptr), m_pkCacheGame(pkGame), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86cc0
void GameAsynch::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c86eb0
unsigned int GameAsynch::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c86ec0
unsigned int GameAsynch::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
