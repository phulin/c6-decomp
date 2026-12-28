#pragma once
#include "GameCore/Exports/TradeManager.hpp"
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
