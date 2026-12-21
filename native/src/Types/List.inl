#pragma once

#include "Types/List.hpp"

namespace Types {

// Linux XP2 RVA 0x2d4d680
template<class T, unsigned int Pool, unsigned int SubID>
List<T, Pool, SubID>::List() = default;

// Linux XP2 RVA 0x2d4d6e0
template<class T, class Allocator, class Tail>
template<class IteratorTail>
bool CustomList_Core<T, Allocator, Tail>::base_iterator<IteratorTail>::operator!=(
    const base_iterator& rhs) const {
    return m_uiCurrPos != rhs.m_uiCurrPos;
}

// Linux XP2 RVA 0x2d4d710
template<class T, class Allocator, class Tail>
template<class IteratorTail>
CustomList_Core<T, Allocator, Tail>::base_iterator<IteratorTail>::~base_iterator() = default;

// The iterator wrappers add no state. At 0x2d4d10b both unwind
// directly through the base_iterator destructor (0x2d4d710).
template<class T, class Allocator, class Tail>
CustomList_Core<T, Allocator, Tail>::iterator::~iterator() = default;

template<class T, unsigned int Pool, unsigned int SubID>
List<T, Pool, SubID>::iterator::~iterator() = default;

} // namespace Types
