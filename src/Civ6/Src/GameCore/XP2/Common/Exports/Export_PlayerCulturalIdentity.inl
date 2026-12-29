#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline void PlayerCulturalIdentity::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int PlayerCulturalIdentity::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerCulturalIdentity::~PlayerCulturalIdentity() = default;
}
