#pragma once

#include "CivTech/Libs/Types/Types_List.h"

namespace Types {

// Linux XP2 RVA 0x2d4db40
inline unsigned NullListNodePolicy::LIST_GetNext() const { return node.uiNext; }

// Linux XP2 RVA 0x2d4dcf0
inline unsigned NullListNodePolicy::LIST_GetPrev() const { return node.uiPrev; }

// Linux XP2 RVA 0x2d4dd20
inline void NullListNodePolicy::LIST_SetNext(unsigned uiNodeIndex) { node.uiNext = uiNodeIndex; }

// Linux XP2 RVA 0x2d4dd00
inline void NullListNodePolicy::LIST_SetPrev(unsigned uiNodeIndex) { node.uiPrev = uiNodeIndex; }

// Linux XP2 RVA 0x2d4de00
inline bool NullListNodePolicy::LIST_GetDeleted() const { return !node.bValid; }

// Linux XP2 RVA 0x2d4dd30
inline void NullListNodePolicy::LIST_SetDeleted(bool bDeleted) { node.bValid = !bDeleted; }

// Linux XP2 RVA 0x2d4ddf0
inline unsigned NullListNodePolicy::SV_GetNext() const { return node.uiNext; }

// Linux XP2 RVA 0x2d4dde0
inline void NullListNodePolicy::SV_SetNext(unsigned uiNodeIndex) { node.uiNext = uiNodeIndex; }

// Linux XP2 RVA 0x2d4ddd0
inline bool NullListNodePolicy::SV_GetDeleted() const { return LIST_GetDeleted(); }

// Linux XP2 RVA 0x2d4df80
inline void NullListNodePolicy::SV_SetDeleted(bool bDeleted) { LIST_SetDeleted(bDeleted); }

} // namespace Types

#include "CivTech/Libs/Types/Types_SparseVector.inl"

namespace Types {

// The index that means "no node".
static constexpr unsigned NoListNode = 0xfffffff;

// Linux XP2 RVA 0x2d4da30
template<class Allocator>
CustomList_Tail_Member<Allocator>::CustomList_Tail_Member() = default;

// Linux XP2 RVA 0x2d4da00
template<class T, class Allocator, bool Reference>
CustomList<T, Allocator, Reference>::CustomList() = default;

// Linux XP2 RVA 0x2d4da10
template<class T, class Allocator, class Tail>
CustomList_Core<T, Allocator, Tail>::CustomList_Core() : m_uiSize(0), m_uiFirst(NoListNode), m_uiLast(NoListNode) {}

// Linux XP2 RVA 0x2d4db10
template<class T, class Allocator, class Tail>
CustomList_Core<T, Allocator, Tail>::base_iterator_tail::base_iterator_tail(CustomList_Core* pFastList)
    : m_pFastList(pFastList) {}

// Linux XP2 RVA 0x2d4daf0
template<class T, class Allocator, class Tail>
template<class IteratorTail>
CustomList_Core<T, Allocator, Tail>::base_iterator<IteratorTail>::base_iterator(unsigned uiPos, CustomList_Core* pVec)
    : IteratorTail(pVec), m_uiCurrPos(uiPos) {}

// Linux XP2 RVA 0x2d4e330
template<class T, class Allocator, class Tail>
CustomList_Core<T, Allocator, Tail>::iterator::iterator(unsigned uiPos, CustomList_Core* pVec)
    : CustomList_Core::template base_iterator<base_iterator_tail>(uiPos, pVec) {}

// Moving past the end starts again at the front.
// Linux XP2 RVA 0x2d4d730
template<class T, class Allocator, class Tail>
template<class IteratorTail>
auto CustomList_Core<T, Allocator, Tail>::base_iterator<IteratorTail>::operator++() -> base_iterator& {
    if (m_uiCurrPos == NoListNode) {
        m_uiCurrPos = this->m_pFastList->m_uiFirst;
    } else {
        m_uiCurrPos = this->m_pFastList->get_allocator()[m_uiCurrPos].LIST_GetNext();
    }
    return *this;
}

// Linux XP2 RVA 0x2d4e320
template<class T, class Allocator, class Tail>
template<class IteratorTail>
unsigned CustomList_Core<T, Allocator, Tail>::base_iterator<IteratorTail>::get_index() const { return m_uiCurrPos; }

// Linux XP2 RVA 0x2d4db70
template<class T, class Allocator, class Tail>
T& CustomList_Core<T, Allocator, Tail>::iterator::operator*() {
    return this->m_pFastList->get_allocator()[this->m_uiCurrPos];
}

// Linux XP2 RVA 0x2d4e290
template<class T, class Allocator, class Tail>
T& CustomList_Core<T, Allocator, Tail>::back() { return this->get_allocator()[m_uiLast]; }

// Linux XP2 RVA 0x2d4db90
template<class T, class Allocator, class Tail>
void CustomList_Core<T, Allocator, Tail>::clear() { UnLink(m_uiFirst, NoListNode); }

// Removes the nodes from uiStart up to but not including uiEnd, last first.
// Linux XP2 RVA 0x2d4dba0
template<class T, class Allocator, class Tail>
void CustomList_Core<T, Allocator, Tail>::UnLink(unsigned uiStart, unsigned uiEnd) {
    if (uiStart == NoListNode) return;
    if (uiStart == m_uiFirst) m_uiFirst = uiEnd;
    const unsigned before = this->get_allocator()[uiStart].LIST_GetPrev();
    unsigned current;
    if (uiEnd == NoListNode) {
        current = m_uiLast;
        m_uiLast = before;
    } else {
        current = this->get_allocator()[uiEnd].LIST_GetPrev();
    }
    while (before != current) {
        T& node = this->get_allocator()[current];
        const unsigned next = node.LIST_GetNext();
        const unsigned previous = node.LIST_GetPrev();
        if (next != NoListNode) this->get_allocator()[next].LIST_SetPrev(previous);
        if (previous != NoListNode) this->get_allocator()[previous].LIST_SetNext(next);
        node.LIST_SetDeleted(true);
        this->get_allocator().FreeIfDeleted(current);
        --m_uiSize;
        current = previous;
    }
}

// Linux XP2 RVA 0x2d4def0
template<class T, class Allocator, class Tail>
void CustomList_Core<T, Allocator, Tail>::push_back_existing(unsigned uiNewIndex) {
    const unsigned last = m_uiLast;
    m_uiLast = uiNewIndex;
    ++m_uiSize;
    if (m_uiFirst == NoListNode) m_uiFirst = uiNewIndex;
    InsertAfter(uiNewIndex, last);
}

// Linux XP2 RVA 0x2d4e1c0
template<class T, class Allocator, class Tail>
void CustomList_Core<T, Allocator, Tail>::InsertAfter(unsigned i, unsigned j) {
    T& node = this->get_allocator()[i];
    if (j == NoListNode) {
        node.LIST_SetNext(NoListNode);
        node.LIST_SetPrev(NoListNode);
    } else {
        T& previous = this->get_allocator()[j];
        const unsigned next = previous.LIST_GetNext();
        node.LIST_SetPrev(j);
        node.LIST_SetNext(next);
        if (next != NoListNode) this->get_allocator()[next].LIST_SetPrev(i);
        previous.LIST_SetNext(i);
    }
}

// Linux XP2 RVA 0x2d4e2b0
template<class T, class Allocator, class Tail>
typename CustomList_Core<T, Allocator, Tail>::iterator CustomList_Core<T, Allocator, Tail>::erase(iterator it) {
    const unsigned next = this->get_allocator()[it.get_index()].LIST_GetNext();
    UnLink(it.get_index(), next);
    return iterator(next, this);
}

} // namespace Types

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
