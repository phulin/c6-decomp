#pragma once
#include "GameCore/Exports/PlayerCulture.hpp"
namespace GameCore::Exports {
inline unsigned int PlayerCulture::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerCulture::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerCulture::~PlayerCulture() = default;
}
