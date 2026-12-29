#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_District.h"
namespace GameCore::Exports {
inline unsigned int District::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int District::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline District::~District() = default;
}
