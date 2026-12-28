#include "auto/GameCore/Exports/GameHistoryManager.inl"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IGameHistoryManager1.hpp"
#include "GameCore/Exports/GameHistoryManager.hpp"

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88580
void GameHistoryManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c88520
void * GameHistoryManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameHistoryManager1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c886f0
unsigned int GameHistoryManager::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c884e0
GameHistoryManager::GameHistoryManager(const GameCore::Game::History::Manager & gameHistoryManager) : m_GameHistoryManager(gameHistoryManager) {
    const_cast<GameCore::Game::History::Manager &>(m_GameHistoryManager) = gameHistoryManager;
    m_uiRefCount = 1;
}

} // namespace GameCore::Exports
