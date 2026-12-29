#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityReligion.h"
namespace GameCore::Exports {
inline unsigned int CityReligion::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityReligion::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline CityReligion::~CityReligion() = default;
}
