#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/FixedBuffer.hpp"
#include "Types/Vector.hpp"

namespace Types {

template<class T>
struct BufferVector : public ::Types::Vector<T, ::Types::LinearAlloc::FixedBuffer<T > > {
    // XP2 declaration 0x2003970
    // XP2 declaration 0x24248c0
    BufferVector(T * ptr, size_t n);
};

} // namespace Types
