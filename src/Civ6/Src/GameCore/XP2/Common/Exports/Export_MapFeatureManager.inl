#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeatureManager.h"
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
