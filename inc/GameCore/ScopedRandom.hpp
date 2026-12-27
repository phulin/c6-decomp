#pragma once

#include "Libraries.hpp"

#include "GameCore/IntRange.hpp"
#include "uint16.hpp"
#include "uint32.hpp"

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
