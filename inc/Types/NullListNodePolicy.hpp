#pragma once

#include "Libraries.hpp"

#include "Types/ListNode.hpp"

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
