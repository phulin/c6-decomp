#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Fixed_BaseInternal.hpp"

namespace Types::LinearAlloc {

template<class T>
struct FixedBuffer : public ::Types::LinearAlloc::Fixed_BaseInternal<T > {
    using LINEAR_BLOCK = typename ::Types::LinearAlloc::Fixed_BaseInternal<T >::LINEAR_BLOCK;
    FixedBuffer();
    // XP2 declaration 0x2007560
    // XP2 declaration 0x24fb8a0
    FixedBuffer(T * pData, const unsigned int nElements);
    // XP2 declaration 0x24fbaa0
    // XP2 declaration 0x2be5f90
    FixedBuffer::LINEAR_BLOCK AllocLinearBlock(const FixedBuffer::LINEAR_BLOCK & kOldBlock, const unsigned int nRequested, bool bExactAmount);
};

} // namespace Types::LinearAlloc
