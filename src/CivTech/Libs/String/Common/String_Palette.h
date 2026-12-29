#pragma once

#include <cstddef>
#include <EASTL/functional.h>
#include <EASTL/map.h>

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_EASTLAllocators.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

template<class TValue, class TAlloc>
class PaletteMap : protected ::String::PaletteT<TAlloc, TValue> {
    class Iterator;
    using PaletteType = ::String::PaletteT<TAlloc, TValue>;
public:
    TValue & operator[](const char *);
    TValue & GetValue(const char *);
    TValue & GetValue(const char *, uint);
    TValue * FindValue(const char *);
    TValue * FindValue(const char *, uint);
    const char * GetPaletteedString(const char *);
    const char * GetPaletteedString(const char *, uint);
    PaletteType & GetStringPalette();
    const PaletteType & GetStringPalette() const;
    Iterator Begin();
    Iterator End();
};

} // namespace String

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace String {

// Linux XP2 RVA 0x290d970
template<class Allocator, class Data>
PaletteT<Allocator, Data>::PaletteT() = default;

} // namespace String
