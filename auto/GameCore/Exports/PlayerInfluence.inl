#pragma once
#include "GameCore/Exports/PlayerInfluence.hpp"
namespace GameCore::Exports {
inline unsigned int PlayerInfluence::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerInfluence::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerInfluence::~PlayerInfluence() = default;
}
