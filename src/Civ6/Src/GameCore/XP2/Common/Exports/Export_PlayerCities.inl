#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCities.h"
namespace GameCore::Exports {
inline unsigned int PlayerCities::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerCities::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerCities::~PlayerCities() = default;
}
