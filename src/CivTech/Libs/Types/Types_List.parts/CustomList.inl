#pragma once

#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_List.parts/ListNodePolicy.inl"
#include "CivTech/Libs/Types/Types_SparseVector.parts/SparseVector.inl"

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
