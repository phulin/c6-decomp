#pragma once
#include "GameCore/Exports/QuestsManager.hpp"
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
