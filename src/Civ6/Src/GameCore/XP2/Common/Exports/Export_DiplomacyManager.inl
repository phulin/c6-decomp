#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
namespace GameCore::Exports {
inline unsigned int DiplomacyManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int DiplomacyManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline DiplomacyManager::~DiplomacyManager() = default;
}
