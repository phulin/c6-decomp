#pragma once
#include "GameCore/Exports/GameAsynch.hpp"
namespace GameCore::Exports {
inline unsigned int GameAsynch::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameAsynch::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameAsynch::~GameAsynch() = default;
}
