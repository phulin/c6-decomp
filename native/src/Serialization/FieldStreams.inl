#pragma once

#include "FAutoVariable.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/Array.inl"
#include "String/BasicT.hpp"
#include <EASTL/list.h>
#include <utility>

// These free XP2 operators take precedence over the scalar stream members.
template<class T, class Owner>
Serialization::OStream& operator<<(Serialization::OStream&, const FAutoVariable<T, Owner>&);
template<class T, class Owner>
Serialization::IStream& operator>>(Serialization::IStream&, FAutoVariable<T, Owner>&);

namespace Serialization {

template<class T, unsigned N, unsigned Bits>
OStream& operator<<(OStream&, const RecycledIDContainer<T, N, Bits>&);
template<class T, unsigned N, unsigned Bits>
IStream& operator>>(IStream&, RecycledIDContainer<T, N, Bits>&);
template<class T>
OStream& operator<<(OStream&, const eastl::vector<T>&);
template<class T>
IStream& operator>>(IStream&, eastl::vector<T>&);
template<class T>
IStream& operator>>(IStream&, eastl::list<T>&);
template<class T>
OStream& operator<<(OStream&, const eastl::list<T>&);
template<class A, String::Encoding E>
OStream& operator<<(OStream&, const String::BasicT<A, E>&);
template<class A, String::Encoding E>
IStream& operator>>(IStream&, String::BasicT<A, E>&);

// Linux XP2 RVA 0x20191f0
// Linux XP2 RVA 0x201cf40
// Linux XP2 RVA 0x2dd87f0
template<class T, class Default>
IStream& ReadVersioned(IStream& stream, T& field, int version, int&& required, Default&& fallback) {
    if (version >= required) stream >> field;
    else field = std::forward<Default>(fallback);
    return stream;
}

} // namespace Serialization
