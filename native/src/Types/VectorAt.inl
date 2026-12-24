#pragma once

#include "Types/Vector.hpp"
#include "Types/ptr64.inl"

namespace Types {

// Linux XP2 RVA 0x1fe4820
// Linux XP2 RVA 0x1fe4d00
template<class T, class A>
const T& Vector<T, A>::at(size_t i) const { return m_kBlock.pBlock[i]; }

} // namespace Types
