#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDistricts.h"
namespace GameCore::Exports {
inline unsigned int PlayerDistricts::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerDistricts::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerDistricts::~PlayerDistricts() = default;
}
