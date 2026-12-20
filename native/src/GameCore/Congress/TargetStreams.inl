#pragma once

#include "Serialization/Array.inl"
#include "Types/StaticArray.hpp"

namespace Serialization {

// Free templates called by the XP2 target streams.
template<class T, size_t N>
OStream& operator<<(OStream&, const ::Types::StaticArray<T, N>&);
template<class T, size_t N>
IStream& operator>>(IStream&, ::Types::StaticArray<T, N>&);
template<class T, class Default>
IStream& ReadVersioned(IStream&, T&, int, int&&, Default&&);

} // namespace Serialization
