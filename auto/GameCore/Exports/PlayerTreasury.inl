#pragma once
#include "GameCore/Exports/PlayerTreasury.hpp"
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
