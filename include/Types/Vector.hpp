#pragma once

#include <cstdint>

namespace Platform {
template<unsigned int ePool, unsigned int nTag> struct StaticHeapAllocator;
}

namespace Types {

// Layout declarations for pending XP2 cache methods. Allocation, copying and
// destruction of native blocks still belong to the pending methods.
namespace Ptr64Support {
template<class T>
union Storage {
    std::uint64_t uiForce64Bit;
    T * ptr;
};
}

template<class T>
class ptr64 {
    Ptr64Support::Storage<T> m_Storage;
};

namespace LinearAlloc {

template<class T>
struct LinearBlock {
    ptr64<T> pBlock;
    unsigned int nElements;
    unsigned int nPadding;
};

template<class STATIC_ALLOC>
struct DefaultStatic {};

template<unsigned int ePool, unsigned int nTag>
struct Default : DefaultStatic<Platform::StaticHeapAllocator<ePool, nTag>> {};

template<class T, unsigned int BUFFER_ELEMENTS, class STATIC_ALLOC>
struct DefaultInlineStatic;

// DWARF records a 208-byte inline allocation for eight visibility layers.
// Other capacities and element sizes have not been checked.
template<class T>
    requires (sizeof(T) == 24)
struct DefaultInlineStatic<T, 8, Platform::StaticHeapAllocator<51, 0>> {
private:
    unsigned char m_aInlineBuffer[208];
};

template<class T, unsigned int BUFFER_ELEMENTS, unsigned int ePool, unsigned int nTag>
struct DefaultInline : DefaultInlineStatic<T, BUFFER_ELEMENTS, Platform::StaticHeapAllocator<ePool, nTag>> {};

} // namespace LinearAlloc

template<class T, class LINEAR_ALLOCATOR>
class Vector : public LINEAR_ALLOCATOR {
    using LINEAR_BLOCK = LinearAlloc::LinearBlock<T>;
protected:
    LINEAR_BLOCK m_kBlock;
    unsigned int m_nCurrSize;
    unsigned int m_nPadding;
};

static_assert(sizeof(Vector<int, LinearAlloc::Default<1, 0>>) == 24);

} // namespace Types
