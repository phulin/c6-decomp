#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/byte.hpp"

namespace Types {

template<class T, class TLinearAlloc>
class SparseVector {
    using VectorType = ::Types::Vector<T, TLinearAlloc >;
    static const unsigned int ms_uiAnchorNodeIndex = 268435455;
protected:
    unsigned int m_uiFirstEmpty;
    unsigned int m_uiSize;
    VectorType m_vec;
public:
    // XP2 declaration 0x27bb690
    // XP2 declaration 0x2d4da40
    // XP2 declaration 0x2d56e60
    SparseVector();
    SparseVector(unsigned int);
    // XP2 declaration 0x27bb6a0
    // XP2 declaration 0x2d4d8e0
    // XP2 declaration 0x2d56d50
    ~SparseVector();
    // XP2 declaration 0x27bb6b0
    void Reserve(unsigned int uiResSize);
    // XP2 declaration 0x2d4de50
    // XP2 declaration 0x2d57270
    unsigned int Alloc(const T & x);
    unsigned int Alloc(T &&);
    // XP2 declaration 0x27bb6e0
    unsigned int Alloc();
    unsigned int Recycle(const T &);
    // XP2 declaration 0x27bb780
    bool is_element_valid(unsigned int uiIndex) const;
    unsigned int size() const;
    unsigned int max_active_index() const;
    unsigned int capacity() const;
    // XP2 declaration 0x27bb6c0
    // XP2 declaration 0x2d4d8c0
    // XP2 declaration 0x2d56d30
    void clear();
    // XP2 declaration 0x27bb760
    void destroy();
    // XP2 declaration 0x27bb7d0
    void Free(unsigned int uiIndex);
    // XP2 declaration 0x2d4dd50
    // XP2 declaration 0x2d57100
    bool FreeIfDeleted(unsigned int uiIndex);
    void operator=(const SparseVector &);
    // XP2 declaration 0x27bb7c0
    // XP2 declaration 0x2d4db30
    // XP2 declaration 0x2d56f50
    T & operator[](unsigned int ui);
    // XP2 declaration 0x2d571e0
    const T & operator[](unsigned int ui) const;
    unsigned int CalcIndex(const void *) const;
    const byte * GetStoragePtr() const;
    unsigned int GetActiveStorageSize() const;
};

} // namespace Types
