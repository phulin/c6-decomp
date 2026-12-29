#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include <algorithm>

namespace Types::LinearAlloc {

// Linux XP2 RVA 0x1fcdfd0
template<class Alloc>
DefaultStatic<Alloc>::DefaultStatic() = default;

// Linux XP2 RVA 0x1fede50
template<class Alloc>
bool DefaultStatic<Alloc>::operator==(DefaultStatic&) { return true; }

// Linux XP2 RVA 0x26c81f0
template<class Alloc>
template<class Block>
Block DefaultStatic<Alloc>::AllocLinearBlock(const Block& old, unsigned requested, bool exact) {
    if (requested == old.nElements) return old;
    Block block;
    if (!exact) {
        if (requested <= old.nElements) return old;
        const unsigned doubled = 2u * old.nElements;
        block.nElements = requested > doubled ? requested : doubled;
    } else {
        block.nElements = requested;
    }
    using T = typename Block::type;
    const unsigned bytes = block.nElements * static_cast<unsigned>(sizeof(T));
    block.pBlock = static_cast<T*>(Alloc::StaticAlloc(bytes, 16));
    return block;
}

// Linux XP2 RVA 0x26c6550
template<class Alloc>
template<class Block>
void DefaultStatic<Alloc>::FreeLinearBlock(const Block& old) {
    Alloc::StaticFree(old.pBlock);
}

} // namespace Types::LinearAlloc
