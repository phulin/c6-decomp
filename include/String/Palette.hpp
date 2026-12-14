#pragma once

#include "Platform/StaticHeapAllocator.hpp"

#include <EASTL/map.h>

#include <cstddef>
#include <cstdint>

namespace String { struct PaletteLifetimeTest; }

namespace Platform {

class ReadWriteLock {
    friend struct String::PaletteLifetimeTest;
    alignas(64) volatile std::int32_t m_iLock;
public:
    // Linux XP2 RVA 0x290da30
    ReadWriteLock() : m_iLock(0) {}
};

} // namespace Platform

namespace Types {

// XP2 DWARF 0x070b6f4a, 0x070b6f61 and 0x070b6fa7.
template<std::size_t TAllocSize, std::size_t TBlockSize, class TMemHook>
class EASTL_LocalBlockAllocator {
    friend struct String::PaletteLifetimeTest;
    struct alloc {
        union {
            unsigned char mem[TAllocSize];
            alloc* mpNext;
        };
    };
    struct block {
        block* mpNext;
        alloc maAllocs[TBlockSize];

        // Linux XP2 RVA 0x290da90
        block() : mpNext(nullptr) {}

        // Linux XP2 RVA 0x290daa0
        alloc* InitFreeList() {
            for (std::size_t i = 1; i < TBlockSize; ++i)
                maAllocs[i - 1].mpNext = &maAllocs[i];
            maAllocs[TBlockSize - 1].mpNext = nullptr;
            return maAllocs;
        }
    };
    block mHeadBlock;
    alloc* mpFree;
    TMemHook mAllocator;

    // Linux XP2 RVA 0x290db70
    void release() {
        for (block* current = mHeadBlock.mpNext; current;) {
            block* next = current->mpNext;
            mAllocator.LocalFree(current);
            current = next;
        }
    }

public:
    // Linux XP2 RVA 0x290d9e0
    explicit EASTL_LocalBlockAllocator(const char*) : mpFree(mHeadBlock.InitFreeList()) {}

    // Each map owns its own inline block, including after an allocator copy.
    // Linux XP2 RVA 0x290db30
    EASTL_LocalBlockAllocator(const EASTL_LocalBlockAllocator&) : mpFree(mHeadBlock.InitFreeList()) {}
    EASTL_LocalBlockAllocator& operator=(const EASTL_LocalBlockAllocator&) = delete;

    // Linux XP2 RVA 0x290da10
    ~EASTL_LocalBlockAllocator() { release(); }

    // Linux XP2 RVA 0x290dc40
    void deallocate(void* memory, std::size_t) {
        if (memory) {
            auto* slot = static_cast<alloc*>(memory);
            slot->mpNext = mpFree;
            mpFree = slot;
        }
    }
};

} // namespace Types

namespace String {

template<unsigned int TBinSize, class TBaseAlloc>
class PaletteAllocator {
    class Bin;
    friend struct PaletteLifetimeTest;
    struct Allocation {
        alignas(16) Allocation* pNext;
    };
public:
    using BaseAllocator = TBaseAlloc;
private:
    Bin* m_pBins;
    Allocation* m_pAllocs;
    BaseAllocator m_BaseAllocator;

    // Linux XP2 RVA 0x290dbb0
    void Release() {
        for (Allocation* current = m_pAllocs; current;) {
            Allocation* next = current->pNext;
            m_BaseAllocator.LocalFree(current);
            current = next;
        }
        m_pBins = nullptr;
        m_pAllocs = nullptr;
    }

public:
    // Linux XP2 RVA 0x290da20
    PaletteAllocator() : m_pBins(nullptr), m_pAllocs(nullptr) {}
    PaletteAllocator(const PaletteAllocator&) = delete;
    PaletteAllocator& operator=(const PaletteAllocator&) = delete;

    // Linux XP2 RVA 0x290da40
    ~PaletteAllocator() { Release(); }
};

// The reflection palette uses 64 local blocks of 48 bytes for map nodes.
// XP2 DWARF 0x070a8ce0 and 0x070a8cf6.
template<class TAlloc, class TUserData>
class PaletteT {
    friend struct PaletteLifetimeTest;
    struct StringNode;
    using Allocator = TAlloc;
    using HashToNodeMap = eastl::map<unsigned int, StringNode*, eastl::less<unsigned int>,
        Types::EASTL_LocalBlockAllocator<48, 64, typename Allocator::BaseAllocator>>;
    HashToNodeMap m_Map;
    Allocator m_Allocator;
    Platform::ReadWriteLock m_Lock;
protected:
    // Linux XP2 RVA 0x290d970
    PaletteT() = default;
    // Linux XP2 RVA 0x290dc60
    ~PaletteT() = default;
};

template<class TValue, class TAlloc>
class PaletteMap : protected PaletteT<TAlloc, TValue> {
    friend struct PaletteLifetimeTest;
public:
    // Linux XP2 RVA 0x290d960
    PaletteMap() = default;
};

} // namespace String
