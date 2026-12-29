#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore {

class ScopedRandom {
    using SeedType = uint32;
    using IntRange = uint16;
protected:
    GameCore::ScopedRandom::SeedType m_ulRandomSeed;
public:
    // XP2 declaration 0x2d4d030
    ScopedRandom(GameCore::ScopedRandom::SeedType ulSeed);
    // XP2 declaration 0x2d4d040
    void Reset(GameCore::ScopedRandom::SeedType ulSeed);
    // XP2 declaration 0x2d4d050
    GameCore::ScopedRandom::IntRange Get(GameCore::ScopedRandom::IntRange usNum, const char * pszLog);
    // XP2 declaration 0x2d4d070
    GameCore::ScopedRandom::SeedType GetSeed() const;
};

} // namespace GameCore

namespace GameCore {
inline ScopedRandom::ScopedRandom(SeedType ulSeed) : m_ulRandomSeed(0) {
    Reset(ulSeed);
}
}
namespace GameCore {
inline void ScopedRandom::Reset(SeedType ulSeed) {
    m_ulRandomSeed = ulSeed;
}
}
namespace GameCore {
inline ScopedRandom::IntRange ScopedRandom::Get(IntRange usNum, const char*) {
    m_ulRandomSeed = 1103515245u * m_ulRandomSeed + 12345u;
    return static_cast<IntRange>(((m_ulRandomSeed >> 16) * usNum) >> 16);
}
}
namespace GameCore {
inline ScopedRandom::SeedType ScopedRandom::GetSeed() const {
    return m_ulRandomSeed;
}
}
