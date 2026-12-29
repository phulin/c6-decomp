#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Unit.h"
namespace GameCore::Exports {
inline unsigned int Unit::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int Unit::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline Unit::~Unit() = default;
}
