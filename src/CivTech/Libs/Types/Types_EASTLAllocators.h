#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/byte.hpp"

namespace Types {

template<std::uint64_t TAllocSize, std::uint64_t TBlockSize, class TMemHook>
class EASTL_LocalBlockAllocator {
    struct alloc;
    struct block;
    struct alloc {
        union {
            byte mem[TAllocSize];
            alloc * mpNext;
        };
    };
    struct block {
        block * mpNext;
        alloc maAllocs[TBlockSize];
        // XP2 declaration 0x290da90
        block();
        // XP2 declaration 0x290daa0
        alloc * InitFreeList();
    };
protected:
    block mHeadBlock;
    alloc * mpFree;
    TMemHook mAllocator;
public:
    // XP2 declaration 0x290d9e0
    EASTL_LocalBlockAllocator(const char *);
    EASTL_LocalBlockAllocator(const TMemHook &);
    // XP2 declaration 0x290db30
    EASTL_LocalBlockAllocator(const EASTL_LocalBlockAllocator & rhs);
    EASTL_LocalBlockAllocator(const EASTL_LocalBlockAllocator &, const char *);
    // XP2 declaration 0x290da10
    ~EASTL_LocalBlockAllocator();
    void * allocate(size_t, int);
    void * allocate(size_t, size_t, size_t, int);
    // XP2 declaration 0x290dc40
    void deallocate(void * p, size_t);
    void deallocate(void *, size_t, size_t, size_t);
    // XP2 declaration 0x290db70
    void release();
    const bool operator==(const EASTL_LocalBlockAllocator &) const;
    const bool operator!=(const EASTL_LocalBlockAllocator &) const;
    const char * get_name() const;
    void set_name(const char *);
};

} // namespace Types
