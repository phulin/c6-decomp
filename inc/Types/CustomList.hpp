#pragma once

#include "Libraries.hpp"

#include "Types/CustomList_Core.hpp"
#include "Types/CustomList_Tail_Member.hpp"

namespace Types {

template<class T, class T_ALLOCATOR, bool bReferenceToAlloc>
class CustomList : public ::Types::CustomList_Core<T, T_ALLOCATOR, ::Types::CustomList_Tail_Member<T_ALLOCATOR > > {
    using TYPE = CustomList;
public:
    // XP2 declaration 0x2d4da00
    // XP2 declaration 0x2d56e20
    CustomList();
    CustomList(unsigned int);
    CustomList(const CustomList::TYPE &);
    const CustomList::TYPE & operator=(const CustomList::TYPE &);
};

} // namespace Types
