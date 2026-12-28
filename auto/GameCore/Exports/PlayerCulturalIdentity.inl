#pragma once
#include "GameCore/Exports/PlayerCulturalIdentity.hpp"
#include "GameCore/Exports/Context.hpp"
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
