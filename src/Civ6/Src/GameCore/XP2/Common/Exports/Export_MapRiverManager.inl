#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapRiverManager.h"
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
