#pragma once

#include "Libraries.hpp"

#include "Platform/StaticHeapAllocator.hpp"
#include "Types/LinearAlloc/DefaultStatic.hpp"

namespace Types::LinearAlloc {

template<unsigned int ePool, unsigned int nTag>
struct Default : public ::Types::LinearAlloc::DefaultStatic<::Platform::StaticHeapAllocator<ePool, nTag> > {
    // XP2 declaration 0x1fcdfc0
    Default();
};

} // namespace Types::LinearAlloc
