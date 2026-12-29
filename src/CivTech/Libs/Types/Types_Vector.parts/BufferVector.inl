#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"

namespace Types {

// Linux XP2 RVA 0x2003970
// Linux XP2 RVA 0x24248c0
template<class T>
BufferVector<T>::BufferVector(T* ptr, size_t n)
    : Vector<T, LinearAlloc::FixedBuffer<T>>(LinearAlloc::FixedBuffer<T>(ptr, static_cast<unsigned>(n))) {}

} // namespace Types
