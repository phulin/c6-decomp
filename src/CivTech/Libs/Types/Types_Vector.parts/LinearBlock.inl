#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_ptr64.parts/ptr64.inl"

namespace Types::LinearAlloc {

// Linux XP2 RVA 0x26c6ea0
template<class T>
LinearBlock<T>::LinearBlock() : pBlock(nullptr), nElements(0), nPadding(0) {}

} // namespace Types::LinearAlloc
