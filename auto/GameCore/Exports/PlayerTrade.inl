#pragma once
#include "GameCore/Exports/PlayerTrade.hpp"
namespace GameCore::Exports {
inline unsigned int PlayerTrade::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerTrade::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerTrade::~PlayerTrade() = default;
}
