#pragma once

#include "Platform/StaticHeapAllocator.hpp"
#include "Types/Vector.hpp"

#include <EASTL/map.h>

#include <cstddef>
#include <cstdint>

namespace Platform {

class ReadWriteLock {
    alignas(64) volatile std::int32_t m_iLock;
};

} // namespace Platform

namespace Types {

// XP2 DWARF 0x070b6f4a, 0x070b6f61 and 0x070b6fa7.
template<std::size_t TAllocSize, std::size_t TBlockSize, class TMemHook>
class EASTL_LocalBlockAllocator {
    struct alloc {
        union {
            unsigned char mem[TAllocSize];
            alloc* mpNext;
        };
    };
    struct block {
        block* mpNext;
        alloc maAllocs[TBlockSize];
    };
    block mHeadBlock;
    alloc* mpFree;
    TMemHook mAllocator;
};

} // namespace Types

namespace String {

template<unsigned int TBinSize, class TBaseAlloc>
class PaletteAllocator {
    class Bin;
    struct Allocation;
public:
    using BaseAllocator = TBaseAlloc;
private:
    Bin* m_pBins;
    Allocation* m_pAllocs;
    BaseAllocator m_BaseAllocator;
};

// The reflection palette uses 64 local blocks of 48 bytes for map nodes.
// XP2 DWARF 0x070a8ce0 and 0x070a8cf6.
template<class TAlloc, class TUserData>
class PaletteT {
    struct StringNode;
    using Allocator = TAlloc;
    using HashToNodeMap = eastl::map<unsigned int, StringNode*, eastl::less<unsigned int>,
        Types::EASTL_LocalBlockAllocator<48, 64, typename Allocator::BaseAllocator>>;
    HashToNodeMap m_Map;
    Allocator m_Allocator;
    Platform::ReadWriteLock m_Lock;
protected:
    ~PaletteT();
};

template<class TValue, class TAlloc>
class PaletteMap : protected PaletteT<TAlloc, TValue> {
public:
    PaletteMap();
};

} // namespace String
