#pragma once
#include "GameCore/Exports/GameStats.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void GameStats::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int GameStats::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameStats::~GameStats() = default;
}
