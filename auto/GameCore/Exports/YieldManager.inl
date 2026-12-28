#pragma once
#include "GameCore/Exports/YieldManager.hpp"
namespace GameCore::Exports {
inline unsigned int YieldManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int YieldManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
