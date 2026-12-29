#pragma once
#include "Civ6/Src/GameCore/Shared/ScopedRandom.h"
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
