#pragma once

#include "Libraries.hpp"

namespace Platform {

template<int POOL, int TAG>
class StaticHeapAllocator {
public:
    // XP2 declaration 0x1fcd990
    // XP2 declaration 0x2053640
    // XP2 declaration 0x243c1d0
    static void * StaticAlloc(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x1fcd9f0
    // XP2 declaration 0x2053660
    // XP2 declaration 0x20974e0
    // XP2 declaration 0x243c1f0
    static void StaticFree(void * pBytes);
    // XP2 declaration 0x2707420
    // XP2 declaration 0x2724d60
    // XP2 declaration 0x2a4f3a0
    void * LocalAlloc(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x27070f0
    // XP2 declaration 0x2724ca0
    // XP2 declaration 0x2a4f4d0
    void LocalFree(void * pBytes);
};

} // namespace Platform
