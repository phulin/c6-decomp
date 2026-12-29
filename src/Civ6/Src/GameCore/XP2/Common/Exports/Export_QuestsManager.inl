#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_QuestsManager.h"
namespace GameCore::Exports {
inline unsigned int QuestsManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int QuestsManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline QuestsManager::~QuestsManager() = default;
}
