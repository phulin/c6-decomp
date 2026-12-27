#pragma once

#include "Libraries.hpp"

namespace Types {

template<class T>
struct SparseVectorNodePolicy {
    bool m_bDeleted;
    unsigned int uiNext;
    T data;
    // XP2 declaration 0x27bbbe0
    SparseVectorNodePolicy();
    SparseVectorNodePolicy(const T &);
    SparseVectorNodePolicy(T &&);
    // XP2 declaration 0x27bbbd0
    unsigned int SV_GetNext() const;
    // XP2 declaration 0x27bbcd0
    void SV_SetNext(unsigned int uiNodeIndex);
    // XP2 declaration 0x27bbcb0
    bool SV_GetDeleted() const;
    // XP2 declaration 0x27bbbc0
    void SV_SetDeleted(bool bDeleted);
    // XP2 declaration 0x27bbcc0
    void SV_Free();
};

} // namespace Types
