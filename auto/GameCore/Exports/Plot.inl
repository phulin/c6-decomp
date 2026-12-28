#pragma once
#include "GameCore/Exports/Plot.hpp"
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
