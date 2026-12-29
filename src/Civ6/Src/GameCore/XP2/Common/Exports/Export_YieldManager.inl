#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_YieldManager.h"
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
