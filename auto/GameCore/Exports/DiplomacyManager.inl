#pragma once
#include "GameCore/Exports/DiplomacyManager.hpp"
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
