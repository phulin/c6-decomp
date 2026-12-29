#pragma once

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
inline GameCore::Random::Random(bool) : m_ulRandomSeed(0), m_ulCallCount(0), m_ulResetCount(0),
                                 m_uiLockCount(0), m_bSynchronous(false) {}
inline GameCore::Random::Random(const Random& kSource)
    : m_ulRandomSeed(kSource.m_ulRandomSeed), m_ulCallCount(kSource.m_ulCallCount),
      m_ulResetCount(kSource.m_ulResetCount), m_uiLockCount(0),
      m_bSynchronous(kSource.m_bSynchronous) {}
inline bool GameCore::Random::operator==(const Random& kSource) const {
    return m_ulRandomSeed == kSource.m_ulRandomSeed;
}

namespace GameCore {
inline bool Random::operator!=(const GameCore::Random & other) const { return !(*this == other); }
}

namespace GameCore {

// Linux XP2 RVA 0x2662080
inline void Random::SetSynchronous(bool value) { m_bSynchronous = value; }

} // namespace GameCore
