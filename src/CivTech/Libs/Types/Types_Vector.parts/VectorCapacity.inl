#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"

namespace Types {

// Linux XP2 RVA 0x2169370
// Linux XP2 RVA 0x21b9950
// Linux XP2 RVA 0x2a520a0
// Linux XP2 RVA 0x2be5b30
template<class T, class A>
unsigned Vector<T, A>::capacity() const { return m_kBlock.nElements; }

} // namespace Types
