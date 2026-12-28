#pragma once
#include "GameCore/Exports/MapRiverManager.hpp"
namespace GameCore::Exports {
inline unsigned int MapRiverManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapRiverManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapRiverManager::~MapRiverManager() = default;
}
