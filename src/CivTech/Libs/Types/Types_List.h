#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Types {

struct ListNode {
    unsigned int uiNext;
    unsigned int uiPrev : 31;
    unsigned int bValid : 1;
};

struct NullListNodePolicy {
    ::Types::ListNode node;
    // XP2 declaration 0x2d4db40
    unsigned int LIST_GetNext() const;
    // XP2 declaration 0x2d4dcf0
    unsigned int LIST_GetPrev() const;
    // XP2 declaration 0x2d4dd20
    void LIST_SetNext(unsigned int uiNodeIndex);
    // XP2 declaration 0x2d4dd00
    void LIST_SetPrev(unsigned int uiNodeIndex);
    // XP2 declaration 0x2d4de00
    bool LIST_GetDeleted() const;
    // XP2 declaration 0x2d4dd30
    void LIST_SetDeleted(bool bDeleted);
    // XP2 declaration 0x2d4ddf0
    unsigned int SV_GetNext() const;
    // XP2 declaration 0x2d4dde0
    void SV_SetNext(unsigned int uiNodeIndex);
    // XP2 declaration 0x2d4ddd0
    bool SV_GetDeleted() const;
    // XP2 declaration 0x2d4df80
    void SV_SetDeleted(bool bDeleted);
};

template<class T>
struct ListNodePolicy : public ::Types::NullListNodePolicy {
    T data;
    ListNodePolicy();
    // XP2 declaration 0x2d4de40
    // XP2 declaration 0x2d57260
    ListNodePolicy(const T & x);
    void SV_Free();
};

template<class T, class T_ALLOCATOR, class TAIL>
class CustomList_Core : public TAIL {
public:
    class const_iterator;
private:
    class base_iterator_tail;
    template<class ITERATOR_TAIL>
    class base_iterator;
public:
    class iterator;
private:
    class base_iterator_tail_const;
    using TYPE = CustomList_Core;
public:
    class const_iterator : public base_iterator<base_iterator_tail_const> {
    public:
        const_iterator();
        // XP2 declaration 0x2d57190
        const_iterator(unsigned int uiPos, const TYPE * pVec);
        ~const_iterator();
        // XP2 declaration 0x2d57210
        const T & operator*() const;
        const T * operator->() const;
    };
private:
    class base_iterator_tail {
    public:
        TYPE * m_pFastList;
        // XP2 declaration 0x2d4db10
        // XP2 declaration 0x2d56f30
        base_iterator_tail(TYPE * pFastList);
    };
    template<class ITERATOR_TAIL>
    class base_iterator : public ITERATOR_TAIL {
    protected:
        unsigned int m_uiCurrPos;
    public:
        base_iterator();
        // XP2 declaration 0x2d4daf0
        // XP2 declaration 0x2d56f10
        base_iterator(unsigned int uiPos, TYPE * pVec);
        // XP2 declaration 0x2d571a0
        base_iterator(unsigned int uiPos, const TYPE * pVec);
        // XP2 declaration 0x2d4d710
        // XP2 declaration 0x2d56bb0
        // XP2 declaration 0x2d57740
        ~base_iterator();
        const base_iterator operator++(int);
        // XP2 declaration 0x2d4d730
        // XP2 declaration 0x2d56b10
        // XP2 declaration 0x2d56bd0
        base_iterator & operator++();
        base_iterator & Inc_prefetch_next();
        const base_iterator operator--(int);
        base_iterator & operator--();
        bool operator==(const base_iterator &) const;
        // XP2 declaration 0x2d4d6e0
        // XP2 declaration 0x2d56ad0
        // XP2 declaration 0x2d56b80
        bool operator!=(const base_iterator & rhs) const;
        bool is_valid();
        // XP2 declaration 0x2d4e320
        // XP2 declaration 0x2d57730
        unsigned int get_index() const;
    };
public:
    class iterator : public base_iterator<base_iterator_tail> {
    public:
        iterator();
        // XP2 declaration 0x2d4e330
        // XP2 declaration 0x2d57750
        iterator(unsigned int uiPos, TYPE * pVec);
        ~iterator();
        // XP2 declaration 0x2d4db70
        // XP2 declaration 0x2d56f80
        T & operator*();
        T * operator->();
    };
protected:
    unsigned int m_uiSize;
    unsigned int m_uiFirst;
    unsigned int m_uiLast;
private:
    class base_iterator_tail_const {
    public:
        const TYPE * m_pFastList;
        // XP2 declaration 0x2d571c0
        base_iterator_tail_const(const TYPE * pFastList);
    };
protected:
    // XP2 declaration 0x2d4da10
    // XP2 declaration 0x2d56e30
    CustomList_Core();
    CustomList_Core(unsigned int);
    CustomList_Core(T_ALLOCATOR *);
    CustomList_Core(const TYPE &);
public:
    const TYPE & operator=(const TYPE &);
    unsigned int insert(iterator, const T &);
    void insert_existing(iterator, unsigned int);
    unsigned int push_front(const T &);
    void push_front_existing(unsigned int);
    // XP2 declaration 0x2d4de10
    // XP2 declaration 0x2d57230
    unsigned int push_back(const T & x);
    // XP2 declaration 0x2d4def0
    // XP2 declaration 0x2d57310
    void push_back_existing(unsigned int uiNewIndex);
    T & front();
    // XP2 declaration 0x2d4e290
    // XP2 declaration 0x2d576a0
    T & back();
    unsigned int front_index() const;
    unsigned int back_index() const;
    const T & front() const;
    const T & back() const;
    bool empty() const;
    unsigned int size() const;
    // XP2 declaration 0x2d4db90
    // XP2 declaration 0x2d56fa0
    void clear();
    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    const_iterator begin_const() const;
    const_iterator end_const() const;
    iterator get_iterator(unsigned int);
    const_iterator get_iterator_const(unsigned int) const;
    iterator erase(unsigned int);
    // XP2 declaration 0x2d4e2b0
    // XP2 declaration 0x2d576c0
    iterator erase(iterator it);
    iterator erase(iterator, iterator);
    void pop_front();
    void pop_back();
    bool is_element_valid(unsigned int) const;
    T & get_element(unsigned int);
    const T & get_element(unsigned int) const;
protected:
    void InsertBefore(unsigned int, unsigned int);
    // XP2 declaration 0x2d4e1c0
    // XP2 declaration 0x2d575d0
    void InsertAfter(unsigned int i, unsigned int j);
    // XP2 declaration 0x2d4dba0
    // XP2 declaration 0x2d56fb0
    void UnLink(unsigned int uiStart, unsigned int uiEnd);
};

template<class T_ALLOCATOR>
class CustomList_Tail_Member {
    using TYPE = CustomList_Tail_Member;
protected:
    T_ALLOCATOR m_kAllocator;
    // XP2 declaration 0x2d4da30
    // XP2 declaration 0x2d56e50
    CustomList_Tail_Member();
    CustomList_Tail_Member(unsigned int);
    CustomList_Tail_Member(const TYPE &);
    // XP2 declaration 0x2d4d690
    // XP2 declaration 0x2d56a80
    ~CustomList_Tail_Member();
    const TYPE & operator=(const TYPE &);
public:
    // XP2 declaration 0x2d571d0
    const T_ALLOCATOR & get_allocator() const;
    // XP2 declaration 0x2d4db20
    // XP2 declaration 0x2d56f40
    T_ALLOCATOR & get_allocator();
};

template<class T, class T_ALLOCATOR, bool bReferenceToAlloc>
class CustomList : public ::Types::CustomList_Core<T, T_ALLOCATOR, ::Types::CustomList_Tail_Member<T_ALLOCATOR > > {
    using TYPE = CustomList;
public:
    // XP2 declaration 0x2d4da00
    // XP2 declaration 0x2d56e20
    CustomList();
    CustomList(unsigned int);
    CustomList(const TYPE &);
    const TYPE & operator=(const TYPE &);
};

} // namespace Types

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_SparseVector.h"

namespace Types {

template<class T, unsigned int AllocPool, unsigned int SubID>
class List : protected ::Types::CustomList<::Types::ListNodePolicy<T>, ::Types::SparseVector<::Types::ListNodePolicy<T>, ::Types::LinearAlloc::Default<AllocPool, SubID> >, false> {
    class const_iterator;
    class iterator;
    using TYPE = List;
    using ALLOC_TYPE = ::Types::SparseVector<::Types::ListNodePolicy<T>, ::Types::LinearAlloc::Default<AllocPool, SubID> >;
    using BASE_TYPE = ::Types::CustomList<::Types::ListNodePolicy<T>, ::Types::SparseVector<::Types::ListNodePolicy<T>, ::Types::LinearAlloc::Default<AllocPool, SubID> >, false>;
    class const_iterator : public ::Types::CustomList_Core<::Types::ListNodePolicy<T>, ::Types::SparseVector<::Types::ListNodePolicy<T>, ::Types::LinearAlloc::Default<AllocPool, SubID> >, ::Types::CustomList_Tail_Member<::Types::SparseVector<::Types::ListNodePolicy<T>, ::Types::LinearAlloc::Default<AllocPool, SubID> > > >::const_iterator {
    public:
        const_iterator();
        // XP2 declaration 0x2d57180
        const_iterator(unsigned int uiPos, const TYPE * pVec);
        ~const_iterator();
        // XP2 declaration 0x2d56bc0
        const T & operator*() const;
        const T * operator->() const;
    };
    class iterator : public ::Types::CustomList_Core<::Types::ListNodePolicy<T>, ::Types::SparseVector<::Types::ListNodePolicy<T>, ::Types::LinearAlloc::Default<AllocPool, SubID> >, ::Types::CustomList_Tail_Member<::Types::SparseVector<::Types::ListNodePolicy<T>, ::Types::LinearAlloc::Default<AllocPool, SubID> > > >::iterator {
    public:
        iterator();
        // XP2 declaration 0x2d4dae0
        // XP2 declaration 0x2d56f00
        iterator(unsigned int uiPos, TYPE * pVec);
        ~iterator();
        // XP2 declaration 0x2d4d720
        // XP2 declaration 0x2d56b00
        T & operator*();
        T * operator->();
    };
public:
    // XP2 declaration 0x2d4d680
    // XP2 declaration 0x2d56a70
    List();
    List(unsigned int);
    List(const List &);
    const TYPE & operator=(const TYPE &);
    unsigned int insert(iterator, const T &);
    unsigned int push_front(const T &);
    // XP2 declaration 0x2d4d780
    // XP2 declaration 0x2d56c10
    unsigned int push_back(const T & x);
    T & front();
    // XP2 declaration 0x2d4d810
    // XP2 declaration 0x2d56ca0
    T & back();
    const T & front() const;
    const T & back() const;
    bool empty() const;
    unsigned int size() const;
    // XP2 declaration 0x2d4d770
    // XP2 declaration 0x2d56b50
    void clear();
    // XP2 declaration 0x2d4d6c0
    // XP2 declaration 0x2d56ab0
    iterator begin();
    // XP2 declaration 0x2d4d6f0
    // XP2 declaration 0x2d56ae0
    iterator end();
    // XP2 declaration 0x2d56b60
    const_iterator begin() const;
    // XP2 declaration 0x2d56b90
    const_iterator end() const;
    const_iterator begin_const() const;
    const_iterator end_const() const;
    iterator get_iterator(unsigned int);
    const_iterator get_iterator_const(unsigned int) const;
    iterator erase(unsigned int);
    // XP2 declaration 0x2d4d830
    // XP2 declaration 0x2d56cb0
    iterator erase(iterator it);
    iterator erase(iterator, iterator);
    void pop_front();
    void pop_back();
    bool is_element_valid(unsigned int) const;
    T & get_element(unsigned int);
    const T & get_element(unsigned int) const;
    const ALLOC_TYPE & get_allocator() const;
    ALLOC_TYPE & get_allocator();
};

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
