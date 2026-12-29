#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline void GameClimateManager::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline GameClimateManager::~GameClimateManager() = default;
}
namespace GameCore::Exports {
inline unsigned int GameClimateManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
