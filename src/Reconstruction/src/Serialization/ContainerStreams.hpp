#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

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
