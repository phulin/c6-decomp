#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"

namespace Serialization {

// Linux XP2 RVA 0x28a2450
template<class T, std::uint64_t N>
OStream& operator<<(OStream& stream, const ::Types::StaticArray<T, N>& values) {
    for (size_t index = 0; index < N; ++index) stream << values[index];
    return stream;
}

// Linux XP2 RVA 0x289d2c0
template<class T, std::uint64_t N>
IStream& operator>>(IStream& stream, ::Types::StaticArray<T, N>& values) {
    for (size_t index = 0; index < N; ++index) stream >> values[index];
    return stream;
}

} // namespace Serialization
