#pragma once
#include "GameCore/Random.hpp"
inline void GameCore::Random::Lock() {
    ++m_uiLockCount;
}
inline void GameCore::Random::Unlock() {
    if (m_uiLockCount != 0) {
        --m_uiLockCount;
    }
}
