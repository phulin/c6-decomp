#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform {

class Allocator {
public:
    virtual void * Allocate(size_t, size_t) = 0;
    virtual void Free(void *) = 0;
    // XP2 declaration 0x2d07660
    void * LocalAlloc(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2d07650
    void LocalFree(void * pBytes);
};

} // namespace Platform

namespace Platform {

template<int POOL, int TAG>
class HeapAllocator : public ::Platform::Allocator {
public:
    // XP2 declaration 0x2a46cf0
    // XP2 declaration 0x2c025a0
    // XP2 declaration 0x2d07510
    // XP2 declaration 0x2d32850
    virtual void * Allocate(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2a46d20
    // XP2 declaration 0x2c025d0
    // XP2 declaration 0x2d07530
    // XP2 declaration 0x2d32880
    virtual void Free(void * pBytes);
};

} // namespace Platform

namespace Platform {

template<int POOL, int TAG>
class TempHeapFallbackAllocator : public ::Platform::Allocator {
public:
    // XP2 declaration 0x2d73730
    virtual void * Allocate(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2d73780
    virtual void Free(void * pBytes);
};

} // namespace Platform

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

namespace Platform {

template<int POOL, int TAG>
class StaticTempAllocator {
public:
    // XP2 declaration 0x2d47d90
    static void * StaticAlloc(size_t nMinSize, size_t nAlign);
    // XP2 declaration 0x2d47c10
    static void StaticFree(void * pBytes);
    void * LocalAlloc(size_t, size_t);
    void LocalFree(void *);
};

} // namespace Platform
