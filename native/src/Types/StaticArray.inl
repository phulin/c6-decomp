#pragma once

#include "Types/StaticArray.hpp"

namespace Types {

// Linux XP2 RVA 0x2707370
template<class T, size_t N>
T& StaticArray<T, N>::at(size_t i) {
    return m_aData[i];
}

} // namespace Types
