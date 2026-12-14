#pragma once

#include <cstdint>
#include <memory>
#include <type_traits>

namespace Platform {
template<unsigned int ePool, unsigned int nTag> struct StaticHeapAllocator;
}

namespace Types {

// The cache owns host allocations. Native allocator pools and inline blocks
// are still outside the implemented cache paths.
namespace Ptr64Support {
template<class T>
union Storage {
    std::uint64_t uiForce64Bit;
    T * ptr = nullptr;
};
}

template<class T>
class ptr64 {
    Ptr64Support::Storage<T> m_Storage;
public:
    operator T*() const { return m_Storage.ptr; }
};

namespace LinearAlloc {

template<class T>
struct LinearBlock {
    ptr64<T> pBlock;
    unsigned int nElements = 0;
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
    unsigned int m_nCurrSize = 0;
    unsigned int m_nPadding = 0;
public:
    Vector() = default;
    Vector(const Vector&) = default;
    Vector(const Vector&) requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> = delete;
    Vector& operator=(const Vector&) = default;
    Vector& operator=(const Vector&) requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> = delete;
    ~Vector() = default;
    ~Vector() requires std::is_same_v<LINEAR_ALLOCATOR, LinearAlloc::Default<1, 0>> {
        if (T* data = m_kBlock.pBlock) {
            std::destroy_n(data, m_nCurrSize);
            std::allocator<T>{}.deallocate(data, m_kBlock.nElements);
        }
    }
    unsigned int size() const { return m_nCurrSize; }
    const T& operator[](std::size_t i) const { return m_kBlock.pBlock[i]; }
};

static_assert(sizeof(Vector<int, LinearAlloc::Default<1, 0>>) == 24);

} // namespace Types
