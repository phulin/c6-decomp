#pragma once
#include "GameCore/Exports/Game.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void Game::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int Game::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline Game::~Game() = default;
}
