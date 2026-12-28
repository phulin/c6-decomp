#pragma once
#include "GameCore/Exports/GameEras.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void GameEras::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int GameEras::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameEras::~GameEras() = default;
}
