#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerVisibilityManager.h"
namespace GameCore::Exports {
inline unsigned int PlayerVisibilityManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerVisibilityManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerVisibilityManager::~PlayerVisibilityManager() = default;
}
