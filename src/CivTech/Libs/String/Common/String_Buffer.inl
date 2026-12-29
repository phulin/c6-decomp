#pragma once

#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"

namespace String {

// Linux XP2 RVA 0x2792990
template<unsigned N>
BufferIOPath<N>::BufferIOPath() = default;

// Linux XP2 RVA 0x2907b00
template<unsigned N>
BufferIOPath<N>::BufferIOPath(const BufferIOPath& other) = default;

// Linux XP2 RVA 0x2907990
template<unsigned N>
BufferIOPath<N>::BufferIOPath(const ::Types::IOPath* text)
    : Buffer<N, WIDE_CHAR>(text) {}

} // namespace String
