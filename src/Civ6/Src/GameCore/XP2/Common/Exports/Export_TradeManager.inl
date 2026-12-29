#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_TradeManager.h"
namespace GameCore::Exports {
inline unsigned int TradeManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int TradeManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline TradeManager::~TradeManager() = default;
}
