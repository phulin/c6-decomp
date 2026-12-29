#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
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
