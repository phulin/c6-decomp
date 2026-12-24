#pragma once

#include "Types/Details/DynamicArrayUtility.hpp"
#include <new>

namespace Types::Details {

// Linux XP2 RVA 0x2d076a0
// Linux XP2 RVA 0x2d1d010
template<bool Pod>
template<class T>
void DynamicArrayUtility<Pod>::construct(T* begin, unsigned count) {
    if constexpr (!Pod) {
        for (unsigned i = 0; i < count; ++i)
            ::new (static_cast<void*>(begin + i)) T;
    }
}

// Linux XP2 RVA 0x2d076d0
// Linux XP2 RVA 0x2d1d040
template<bool Pod>
template<class T>
void DynamicArrayUtility<Pod>::destruct(T* begin, unsigned count) {
    if constexpr (!Pod) {
        for (unsigned i = 0; i < count; ++i)
            begin[i].~T();
    }
}

} // namespace Types::Details
