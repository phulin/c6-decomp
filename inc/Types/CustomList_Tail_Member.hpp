#pragma once

#include "Libraries.hpp"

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
    CustomList_Tail_Member(const CustomList_Tail_Member::TYPE &);
    // XP2 declaration 0x2d4d690
    // XP2 declaration 0x2d56a80
    ~CustomList_Tail_Member();
    const CustomList_Tail_Member::TYPE & operator=(const CustomList_Tail_Member::TYPE &);
public:
    // XP2 declaration 0x2d571d0
    const T_ALLOCATOR & get_allocator() const;
    // XP2 declaration 0x2d4db20
    // XP2 declaration 0x2d56f40
    T_ALLOCATOR & get_allocator();
};

} // namespace Types
