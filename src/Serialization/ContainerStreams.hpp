#pragma once

#include "GameCore/IndexList.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"

namespace Serialization {

// XP2 uses free overloads for nested containers, ahead of the scalar
// stream member templates. Keep the non-type arguments in their ABI order.
template<class T, class A>
OStream& operator<<(OStream&, const ::Types::Vector<T, A>&);
template<class T, class A>
IStream& operator>>(IStream&, ::Types::Vector<T, A>&);
template<class T, size_t N>
OStream& operator<<(OStream&, const ::Types::StaticArray<T, N>&);
template<class T, size_t N>
IStream& operator>>(IStream&, ::Types::StaticArray<T, N>&);
template<class T, class C, const C& (*F)()>
OStream& operator<<(OStream&, const GameCore::IndexList<T, C, F, void>&);
template<class T, class C, const C& (*F)()>
IStream& operator>>(IStream&, GameCore::IndexList<T, C, F, void>&);

} // namespace Serialization
