#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/LinearBlock.hpp"

namespace Types::LinearAlloc {

template<class T>
struct Fixed_BaseInternal {
    using LINEAR_BLOCK = ::Types::LinearAlloc::LinearBlock<T >;
    Fixed_BaseInternal::LINEAR_BLOCK m_kFixedBlock;
    // XP2 declaration 0x2005440
    // XP2 declaration 0x243bcc0
    void FreeLinearBlock(const Fixed_BaseInternal::LINEAR_BLOCK & kOldBlock);
    bool operator==(Fixed_BaseInternal &);
    bool operator!=(Fixed_BaseInternal &);
};

} // namespace Types::LinearAlloc
