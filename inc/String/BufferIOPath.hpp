#pragma once

#include "Libraries.hpp"

#include "String/Buffer.hpp"
#include "Types/IOPath.hpp"
#include "uint.hpp"

namespace String {

template<unsigned int SIZE>
class BufferIOPath : public ::String::Buffer<SIZE, ::String::WIDE_CHAR> {
public:
    // XP2 declaration 0x2792990
    BufferIOPath();
    // XP2 declaration 0x2907b00
    BufferIOPath(const BufferIOPath & sRhs);
    // XP2 declaration 0x2907990
    BufferIOPath(const ::Types::IOPath * szRhs);
    BufferIOPath(const ::Types::IOPath *, const uint);
};

} // namespace String
