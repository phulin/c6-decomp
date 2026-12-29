#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Plot.h"
namespace GameCore::Exports {
inline unsigned int Plot::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int Plot::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline Plot::~Plot() = default;
}
