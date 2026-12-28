#pragma once
#include "GameCore/Exports/GameHistoryManager.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void GameHistoryManager::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int GameHistoryManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameHistoryManager::~GameHistoryManager() = default;
}
