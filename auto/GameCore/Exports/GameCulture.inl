#pragma once
#include "GameCore/Exports/GameCulture.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void GameCulture::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int GameCulture::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameCulture::~GameCulture() = default;
}
