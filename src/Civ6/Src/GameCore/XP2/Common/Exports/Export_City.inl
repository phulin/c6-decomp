#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_City.h"
namespace GameCore::Exports {
inline unsigned int City::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int City::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline City::~City() = default;
}
