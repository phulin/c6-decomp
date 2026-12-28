#pragma once
#include "GameCore/Exports/MapFeatureManager.hpp"
namespace GameCore::Exports {
inline unsigned int MapFeatureManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapFeatureManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapFeatureManager::~MapFeatureManager() = default;
}
