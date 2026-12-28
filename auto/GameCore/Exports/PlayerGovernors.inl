#pragma once
#include "GameCore/Exports/PlayerGovernors.hpp"
#include "GameCore/Exports/Context.hpp"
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
