#pragma once

#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_List.parts/CustomList.inl"
#include "CivTech/Libs/Types/Types_SparseVector.parts/SparseVector.inl"

namespace Types {

// Linux XP2 RVA 0x2d4d680
template<class T, unsigned int Pool, unsigned int SubID>
List<T, Pool, SubID>::List() = default;

// Linux XP2 RVA 0x2d4d690
// Linux XP2 RVA 0x2d56a80
template<class Allocator>
CustomList_Tail_Member<Allocator>::~CustomList_Tail_Member() {
    m_kAllocator.clear();
}

// Linux XP2 RVA 0x2d4db20
template<class Allocator>
Allocator& CustomList_Tail_Member<Allocator>::get_allocator() {
    return m_kAllocator;
}

// Linux XP2 RVA 0x2d4de40
template<class T>
ListNodePolicy<T>::ListNodePolicy(const T& x) : data(x) {}

// Linux XP2 RVA 0x2d4de10
template<class T, class Allocator, class Tail>
unsigned CustomList_Core<T, Allocator, Tail>::push_back(const T& x) {
    const unsigned index = this->get_allocator().Alloc(x);
    push_back_existing(index);
    return index;
}

// Linux XP2 RVA 0x2d4d780
template<class T, unsigned int Pool, unsigned int SubID>
unsigned List<T, Pool, SubID>::push_back(const T& x) {
    return BASE_TYPE::push_back(ListNodePolicy<T>(x));
}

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

// Linux XP2 RVA 0x2d4dae0
template<class T, unsigned int Pool, unsigned int SubID>
List<T, Pool, SubID>::iterator::iterator(unsigned uiPos, List* pVec) : BASE_TYPE::iterator(uiPos, pVec) {}

// Linux XP2 RVA 0x2d4d720
template<class T, unsigned int Pool, unsigned int SubID>
T& List<T, Pool, SubID>::iterator::operator*() { return BASE_TYPE::iterator::operator*().data; }

// Linux XP2 RVA 0x2d4d6c0
template<class T, unsigned int Pool, unsigned int SubID>
typename List<T, Pool, SubID>::iterator List<T, Pool, SubID>::begin() { return iterator(this->m_uiFirst, this); }

// Linux XP2 RVA 0x2d4d6f0
template<class T, unsigned int Pool, unsigned int SubID>
typename List<T, Pool, SubID>::iterator List<T, Pool, SubID>::end() { return iterator(NoListNode, this); }

// Linux XP2 RVA 0x2d4d770
template<class T, unsigned int Pool, unsigned int SubID>
void List<T, Pool, SubID>::clear() { BASE_TYPE::clear(); }

// Linux XP2 RVA 0x2d4d810
template<class T, unsigned int Pool, unsigned int SubID>
T& List<T, Pool, SubID>::back() { return BASE_TYPE::back().data; }

// Linux XP2 RVA 0x2d4d830
template<class T, unsigned int Pool, unsigned int SubID>
typename List<T, Pool, SubID>::iterator List<T, Pool, SubID>::erase(iterator it) {
    return iterator(BASE_TYPE::erase(it).get_index(), this);
}

} // namespace Types
