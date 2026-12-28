#pragma once
#include "GameCore/Exports/PlayerVisibilityManager.hpp"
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
