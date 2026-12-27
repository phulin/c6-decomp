#pragma once

#include "Libraries.hpp"

#include "Types/CustomList.hpp"
#include "Types/CustomList_Core.hpp"
#include "Types/CustomList_Tail_Member.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/ListNodePolicy.hpp"
#include "Types/SparseVector.hpp"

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
