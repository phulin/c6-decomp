#include "Civ6/Src/GameCore/Shared/ScopedRandom.h"

namespace GameCore {

// Linux XP2 RVA 0x2d4d030
ScopedRandom::ScopedRandom(SeedType ulSeed) : m_ulRandomSeed(0) {
    Reset(ulSeed);
}

// Linux XP2 RVA 0x2d4d040
void ScopedRandom::Reset(SeedType ulSeed) {
    m_ulRandomSeed = ulSeed;
}

// Linux XP2 RVA 0x2d4d050
ScopedRandom::IntRange ScopedRandom::Get(IntRange usNum, const char*) {
    m_ulRandomSeed = 1103515245u * m_ulRandomSeed + 12345u;
    return static_cast<IntRange>(((m_ulRandomSeed >> 16) * usNum) >> 16);
}

// Linux XP2 RVA 0x2d4d070
ScopedRandom::SeedType ScopedRandom::GetSeed() const {
    return m_ulRandomSeed;
}

} // namespace GameCore
