#pragma once
#include "GameCore/Exports/GameTechs.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void GameTechs::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int GameTechs::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameTechs::~GameTechs() = default;
}
