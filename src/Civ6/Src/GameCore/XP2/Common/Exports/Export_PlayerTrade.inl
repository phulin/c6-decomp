#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTrade.h"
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
