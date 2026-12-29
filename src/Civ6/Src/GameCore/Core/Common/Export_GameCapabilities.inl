#pragma once

#include "Civ6/Src/GameCore/Core/Common/Export_GameCapabilities.h"
namespace GameCore::Exports {
inline unsigned int GameCapabilities::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameCapabilities::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameCapabilities::~GameCapabilities() = default;
}
