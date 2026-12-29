#pragma once

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/String/Common/String_Buffer.parts/BufferIOPath.inl"

namespace Path {

// Linux XP2 RVA 0x28e8b00
inline FixedBuffer::FixedBuffer() : String::BufferIOPath<260>() {}

// Linux XP2 RVA 0x2907af0
inline FixedBuffer::FixedBuffer(const FixedBuffer& source)
    : String::BufferIOPath<260>(source) {}

// Linux XP2 RVA 0x2907980
inline FixedBuffer::FixedBuffer(const Types::IOPath* source)
    : String::BufferIOPath<260>(source) {}

} // namespace Path
