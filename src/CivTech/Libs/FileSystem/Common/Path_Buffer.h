#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_IOPath.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

// Linux XP2 RVA 0x28e8b00
inline FixedBuffer::FixedBuffer() : String::BufferIOPath<260>() {}

// Linux XP2 RVA 0x2907af0
inline FixedBuffer::FixedBuffer(const FixedBuffer& source)
    : String::BufferIOPath<260>(source) {}

// Linux XP2 RVA 0x2907980
inline FixedBuffer::FixedBuffer(const Types::IOPath* source)
    : String::BufferIOPath<260>(source) {}

} // namespace Path
