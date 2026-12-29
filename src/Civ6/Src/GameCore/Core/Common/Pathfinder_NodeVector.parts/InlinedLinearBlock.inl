#pragma once

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include <new>

namespace Types::LinearAlloc {

// Linux XP2 RVA 0x2a527c0
template<class T, unsigned N>
InlinedLinearBlock<T, N>::InlinedLinearBlock()
    : pBlock(nullptr), nElements(N), nCurrSize(0) {}

// Linux XP2 RVA 0x2a52820
template<class T, unsigned N>
T* InlinedLinearBlock<T, N>::data() {
    return nElements <= N ? reinterpret_cast<T*>(aInlineBuffer) : static_cast<T*>(pBlock);
}

// Linux XP2 RVA 0x2a52b40
template<class T, unsigned N>
unsigned InlinedLinearBlock<T, N>::capacity() const { return nElements; }

// Linux XP2 RVA 0x2a53800
template<class T, unsigned N>
unsigned InlinedLinearBlock<T, N>::size() const { return nCurrSize; }

// Linux XP2 RVA 0x2a52970
template<class T, unsigned N>
void InlinedLinearBlock<T, N>::set_size(unsigned nNewSize) {
    nCurrSize = static_cast<size_type>(nNewSize);
}

// Linux XP2 RVA 0x2a528b0
template<class T, unsigned N>
void* InlinedLinearBlock<T, N>::release() {
    nCurrSize = 0;
    const auto oldCapacity = nElements;
    nElements = N;
    if (oldCapacity <= N) return nullptr;
    return pBlock;
}

// Linux XP2 RVA 0x2a52df0
template<class T, unsigned N>
bool InlinedLinearBlock<T, N>::needs_external_allocation(size_t count) const {
    return count > N;
}

// Linux XP2 RVA 0x2a52910
template<class T, unsigned N>
bool InlinedLinearBlock<T, N>::has_external_allocation() const {
    return nElements > N;
}

// Linux XP2 RVA 0x2a52e80
template<class T, unsigned N>
void InlinedLinearBlock<T, N>::set_external_allocation(ALLOCATOR_BLOCK block) {
    if (block.nElements > N) {
        nElements = static_cast<capacity_type>(block.nElements);
        ::new (&pBlock) ::Types::ptr64<T>(block.pBlock);
    }
}

// Linux XP2 RVA 0x2a52840
template<class T, unsigned N>
auto InlinedLinearBlock<T, N>::get_external_allocation_block() -> ALLOCATOR_BLOCK {
    ALLOCATOR_BLOCK block;
    if (has_external_allocation()) {
        block.nElements = nElements;
        block.pBlock = data();
    }
    return block;
}

// Linux XP2 RVA 0x2a52e90
template<class T, unsigned N>
auto InlinedLinearBlock<T, N>::get_internal_allocation_block() -> ALLOCATOR_BLOCK {
    ALLOCATOR_BLOCK block;
    if (!has_external_allocation()) {
        block.nElements = nElements;
        block.pBlock = data();
    }
    return block;
}

} // namespace Types::LinearAlloc
