#pragma once

#include "Civ6/Src/GameCore/Shared/Random.h"
inline void GameCore::Random::Lock() {
    ++m_uiLockCount;
}
inline void GameCore::Random::Unlock() {
    if (m_uiLockCount != 0) {
        --m_uiLockCount;
    }
}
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
inline const GameCore::Random::SeedHistory& GameCore::Random::GetSeedHistory() const {
    static const SeedHistory empty{};
    return empty;
}
inline void GameCore::Random::Uninitialize() {
}
inline void GameCore::Random::RecordCallStack() {
}
inline uint32 GameCore::Random::GetCallCount() const {
    return m_ulCallCount;
}
inline uint32 GameCore::Random::GetResetCount() const {
    return m_ulResetCount;
}
inline bool GameCore::Random::GetCallStackDebuggingEnabled() const {
    return false;
}
inline void GameCore::Random::SetCallStackDebuggingEnabled(bool enabled) {
}
inline void GameCore::Random::ClearCallstacks() {
}
namespace GameCore {
inline bool Random::operator!=(const GameCore::Random & other) const { return !(*this == other); }
}
namespace GameCore {
inline AutoVariableString Random::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ulRandomSeed=%u, m_ulCallCount=%u, m_ulResetCount=%u, m_bSynchronous=%i",
        m_ulRandomSeed, m_ulCallCount, m_ulResetCount, m_bSynchronous);
    return text;
}
}

namespace GameCore {

// Linux XP2 RVA 0x2662080
inline void Random::SetSynchronous(bool value) { m_bSynchronous = value; }

} // namespace GameCore
