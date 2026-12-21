#pragma once

#include "Types/DynamicArray.hpp"

namespace Types {

// Linux XP2 RVA 0x2d07430
// Linux XP2 RVA 0x2d1ce60
template<class T, class MemHook, bool Pod>
DynamicArray<T, MemHook, Pod>::~DynamicArray() {
    deallocate();
}

} // namespace Types
