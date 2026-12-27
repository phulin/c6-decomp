#pragma once

#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "Types/StaticArray.inl"

namespace Serialization {

// Linux XP2 RVA 0x28a2450
template<class T, unsigned long long N>
OStream& operator<<(OStream& stream, const ::Types::StaticArray<T, N>& values) {
    for (size_t index = 0; index < N; ++index) stream << values[index];
    return stream;
}

// Linux XP2 RVA 0x289d2c0
template<class T, unsigned long long N>
IStream& operator>>(IStream& stream, ::Types::StaticArray<T, N>& values) {
    for (size_t index = 0; index < N; ++index) stream >> values[index];
    return stream;
}

} // namespace Serialization
