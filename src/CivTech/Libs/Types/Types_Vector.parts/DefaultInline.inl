#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"

#include <cstdint>

namespace Types::LinearAlloc {

// Linux XP2 RVA 0x21e0220
template<class T, unsigned N, unsigned Pool, unsigned Tag>
DefaultInline<T, N, Pool, Tag>::DefaultInline() = default;

// Linux XP2 RVA 0x21e0230
template<class T, unsigned N, class A>
DefaultInlineStatic<T, N, A>::DefaultInlineStatic() = default;

// Linux XP2 RVA 0x1ffb260
template<class T, unsigned N, class A>
bool DefaultInlineStatic<T, N, A>::operator==(DefaultInlineStatic& other) { return this == &other; }

// Linux XP2 RVA 0x2053630
template<class T, unsigned N, class A>
typename DefaultInlineStatic<T, N, A>::type* DefaultInlineStatic<T, N, A>::GetAlignedBuffer() {
    const auto address = reinterpret_cast<std::uintptr_t>(m_aInlineBuffer);
    return reinterpret_cast<T*>((address + 15) & ~std::uintptr_t(15));
}

// Linux XP2 RVA 0x2053530
template<class T, unsigned N, class A>
LinearBlock<T> DefaultInlineStatic<T, N, A>::AllocLinearBlock(
        const LINEAR_BLOCK& old, unsigned count, bool exact) {
    if (count <= N) {
        LINEAR_BLOCK block;
        block.nElements = N;
        block.pBlock = GetAlignedBuffer();
        return block;
    }
    if (count == old.nElements) return old;
    LINEAR_BLOCK block;
    if (!exact) {
        if (count <= old.nElements) return old;
        const unsigned doubled = 2 * old.nElements;
        block.nElements = count > doubled ? count : doubled;
    } else {
        block.nElements = count;
    }
    const unsigned bytes = block.nElements * static_cast<unsigned>(sizeof(T));
    block.pBlock = static_cast<T*>(A::StaticAlloc(bytes, DefaultAlignment));
    return block;
}

// Linux XP2 RVA 0x20535f0
template<class T, unsigned N, class A>
void DefaultInlineStatic<T, N, A>::FreeLinearBlock(const LINEAR_BLOCK& block) {
    if (block.pBlock != GetAlignedBuffer()) A::StaticFree(block.pBlock);
}

} // namespace Types::LinearAlloc
