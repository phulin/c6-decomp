#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"

namespace Types::LinearAlloc {

// The buffer belongs to the caller.
// Linux XP2 RVA 0x2005440
template<class T>
void Fixed_BaseInternal<T>::FreeLinearBlock(const LINEAR_BLOCK&) {}

// Linux XP2 RVA 0x2007560
template<class T>
FixedBuffer<T>::FixedBuffer(T* pData, const unsigned int nElements) {
    this->m_kFixedBlock.pBlock = pData;
    this->m_kFixedBlock.nElements = nElements;
}

// Linux XP2 RVA 0x2be5f90
template<class T>
typename FixedBuffer<T>::LINEAR_BLOCK FixedBuffer<T>::AllocLinearBlock(const LINEAR_BLOCK&, const unsigned int, bool) {
    return this->m_kFixedBlock;
}

} // namespace Types::LinearAlloc
