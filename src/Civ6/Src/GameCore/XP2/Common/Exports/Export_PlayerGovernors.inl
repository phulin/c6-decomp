#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline void PlayerGovernors::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int PlayerGovernors::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerGovernors::~PlayerGovernors() = default;
}
