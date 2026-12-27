#pragma once

#include "Libraries.hpp"

#include "String/BufferIOPath.hpp"
#include "Types/IOPath.hpp"
#include "uint.hpp"

namespace Path {

class FixedBuffer : public ::String::BufferIOPath<260> {
public:
    // XP2 declaration 0x28e8b00
    FixedBuffer();
    // XP2 declaration 0x2907af0
    FixedBuffer(const Path::FixedBuffer & sRhs);
    // XP2 declaration 0x2907980
    FixedBuffer(const ::Types::IOPath * szRhs);
    FixedBuffer(const ::Types::IOPath *, const uint);
    bool Concat(const ::Types::IOPath *);
    bool ToAbsolute();
    bool ToAbsoluteSafe();
    Path::FixedBuffer operator=(const char *);
    const wchar_t * printable_c_str();
};

} // namespace Path
