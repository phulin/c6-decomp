#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTreasury.h"
namespace GameCore::Exports {
inline unsigned int PlayerTreasury::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerTreasury::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerTreasury::~PlayerTreasury() = default;
}
