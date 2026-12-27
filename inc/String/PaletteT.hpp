#pragma once

#include "Libraries.hpp"

#include "Platform/ReadWriteLock.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "Types/EASTL_LocalBlockAllocator.hpp"
#include "uint.hpp"

namespace String {

template<class TAlloc, class TUserData>
class PaletteT {
    struct StringNode;
    using Allocator = TAlloc;
    using HashToNodeMap = eastl::map<unsigned int, StringNode *, eastl::less<unsigned int>, ::Types::EASTL_LocalBlockAllocator<48, 64, ::Platform::StaticHeapAllocator<5, 0> > >;
    struct StringNode : public TUserData {
        StringNode * pNext;
        char * GetStr() const;
    };
protected:
    HashToNodeMap m_Map;
    Allocator m_Allocator;
    ::Platform::ReadWriteLock m_Lock;
public:
    // XP2 declaration 0x290d970
    PaletteT();
    PaletteT(typename TAlloc::BaseAllocator &);
    const char * Get(const char *);
    const char * Get(const char *, size_t);
    TUserData * GetUserData(const char *);
    TUserData * GetUserData(const char *, size_t);
    const char * Find(const char *);
    const char * Find(const char *, size_t);
    TUserData * FindUserData(const char *);
    TUserData * FindUserData(const char *, size_t);
    const char * GetStringFromHash(uint) const;
protected:
    const StringNode * FindNode(const char *, size_t);
    const StringNode * GetNode(const char *, size_t);
};

} // namespace String
