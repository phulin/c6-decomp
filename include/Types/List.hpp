#pragma once

#include "Types/Vector.hpp"

namespace Types {

// XP2 DWARF Types_List.h, including the embedded sparse allocator used by
// both Lua state lists (0x070b7171, 0x070b8bcd, 0x0b5d4a82).
struct ListNode {
    unsigned int uiNext;
    unsigned int uiPrev : 31;
    unsigned int bValid : 1;
};

struct NullListNodePolicy {
    ListNode node;
};

template<class T>
struct ListNodePolicy : NullListNodePolicy {
    T data;
};

template<class T, class TLinearAlloc>
class SparseVector {
    using VectorType = Vector<T, TLinearAlloc>;
    unsigned int m_uiFirstEmpty;
    unsigned int m_uiSize;
    VectorType m_vec;
};

template<class T_ALLOCATOR>
class CustomList_Tail_Member {
protected:
    T_ALLOCATOR m_kAllocator;
};

template<class T, class T_ALLOCATOR, class TAIL>
class CustomList_Core : public TAIL {
    unsigned int m_uiSize;
    unsigned int m_uiFirst;
    unsigned int m_uiLast;
};

template<class T, class T_ALLOCATOR, bool bReferenceToAlloc>
class CustomList;

template<class T, class T_ALLOCATOR>
class CustomList<T, T_ALLOCATOR, false>
    : public CustomList_Core<T, T_ALLOCATOR, CustomList_Tail_Member<T_ALLOCATOR>> {};

template<class T, unsigned int AllocPool, unsigned int SubID>
class List : protected CustomList<ListNodePolicy<T>,
    SparseVector<ListNodePolicy<T>, LinearAlloc::Default<AllocPool, SubID>>, false> {};

} // namespace Types
