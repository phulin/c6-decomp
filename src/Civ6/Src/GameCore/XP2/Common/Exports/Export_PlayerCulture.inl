#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulture.h"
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
