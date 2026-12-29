#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_ptr64.parts/ptr64.inl"

namespace Types {

// Linux XP2 RVA 0x1fe4820
// Linux XP2 RVA 0x1fe4d00
template<class T, class A>
const T& Vector<T, A>::at(size_t i) const { return m_kBlock.pBlock[i]; }

// Linux XP2 RVA 0x2a02450
template<class T, class A>
const T* Vector<T, A>::cbegin() const { return m_kBlock.pBlock; }

// Linux XP2 RVA 0x2a02460
template<class T, class A>
const T* Vector<T, A>::cend() const { return m_kBlock.pBlock + m_nCurrSize; }

} // namespace Types
