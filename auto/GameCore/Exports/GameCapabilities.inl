#pragma once
#include "GameCore/Exports/GameCapabilities.hpp"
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
