#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapUnits.h"
namespace GameCore::Exports {
inline unsigned int MapUnits::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapUnits::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapUnits::~MapUnits() = default;
}
