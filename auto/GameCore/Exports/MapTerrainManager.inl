#pragma once
#include "GameCore/Exports/MapTerrainManager.hpp"
namespace GameCore::Exports {
inline unsigned int MapTerrainManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapTerrainManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapTerrainManager::~MapTerrainManager() = default;
}
