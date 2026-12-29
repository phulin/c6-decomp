#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerVisibility.h"
namespace GameCore::Exports {
inline unsigned int PlayerVisibility::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerVisibility::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerVisibility::~PlayerVisibility() = default;
}
