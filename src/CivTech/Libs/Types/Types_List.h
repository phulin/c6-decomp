#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Types {

struct ListNode {
    unsigned int uiNext;
    unsigned int uiPrev : 31;
    unsigned int bValid : 1;
};

} // namespace Types

namespace Types {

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

} // namespace Types

namespace Types {

template<class T>
struct ListNodePolicy : public ::Types::NullListNodePolicy {
    T data;
    ListNodePolicy();
    // XP2 declaration 0x2d4de40
    // XP2 declaration 0x2d57260
    ListNodePolicy(const T & x);
    void SV_Free();
};

} // namespace Types

namespace Types {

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

} // namespace Types

namespace Types {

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

} // namespace Types

namespace Types {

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

} // namespace Types
