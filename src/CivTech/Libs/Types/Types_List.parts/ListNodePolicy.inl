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
