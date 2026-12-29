#pragma once
#include "CivTech/Libs/Types/Types_List.parts/List.inl"

namespace Types {

template<class T, class A>
const T& SparseVector<T, A>::operator[](unsigned index) const { return m_vec[index]; }

template<class Allocator>
const Allocator& CustomList_Tail_Member<Allocator>::get_allocator() const { return m_kAllocator; }

template<class T, class Allocator, class Tail>
CustomList_Core<T, Allocator, Tail>::base_iterator_tail_const::base_iterator_tail_const(const CustomList_Core* list)
    : m_pFastList(list) {}

template<class T, class Allocator, class Tail>
template<class IteratorTail>
CustomList_Core<T, Allocator, Tail>::base_iterator<IteratorTail>::base_iterator(unsigned index, const CustomList_Core* list)
    : IteratorTail(list), m_uiCurrPos(index) {}

template<class T, class Allocator, class Tail>
CustomList_Core<T, Allocator, Tail>::const_iterator::const_iterator(unsigned index, const CustomList_Core* list)
    : CustomList_Core::template base_iterator<base_iterator_tail_const>(index, list) {}

template<class T, class Allocator, class Tail>
CustomList_Core<T, Allocator, Tail>::const_iterator::~const_iterator() = default;

template<class T, class Allocator, class Tail>
const T& CustomList_Core<T, Allocator, Tail>::const_iterator::operator*() const {
    return this->m_pFastList->get_allocator()[this->m_uiCurrPos];
}

template<class T, unsigned Pool, unsigned SubID>
List<T, Pool, SubID>::const_iterator::const_iterator(unsigned index, const List* list)
    : BASE_TYPE::const_iterator(index, list) {}

template<class T, unsigned Pool, unsigned SubID>
List<T, Pool, SubID>::const_iterator::~const_iterator() = default;

template<class T, unsigned Pool, unsigned SubID>
const T& List<T, Pool, SubID>::const_iterator::operator*() const {
    return BASE_TYPE::const_iterator::operator*().data;
}

template<class T, unsigned Pool, unsigned SubID>
typename List<T, Pool, SubID>::const_iterator List<T, Pool, SubID>::begin() const {
    return const_iterator(this->m_uiFirst, this);
}

template<class T, unsigned Pool, unsigned SubID>
typename List<T, Pool, SubID>::const_iterator List<T, Pool, SubID>::end() const {
    return const_iterator(NoListNode, this);
}

} // namespace Types
