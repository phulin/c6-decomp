#pragma once

#include "FAutoVariable.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/Array.inl"
#include "String/BasicT.hpp"
#include <EASTL/list.h>
#include <type_traits>
#include <utility>

// These free XP2 operators take precedence over the scalar stream members.
template<class T, class Owner>
Serialization::OStream& operator<<(Serialization::OStream&, const FAutoVariable<T, Owner>&);
template<class T, class Owner>
Serialization::IStream& operator>>(Serialization::IStream&, FAutoVariable<T, Owner>&);

namespace Serialization {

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
    if (version >= required) {
        stream >> field;
    } else C6If(C6Bool<std::is_enum<std::decay_t<Default>>::value &&
                         !std::is_assignable<T&, Default&&>::value>(), [&](auto id) {
        // XP2 0x29aa7d0 converts the scoped default to the archived integer.
        id(field) = static_cast<std::underlying_type_t<std::decay_t<decltype(id(fallback))>>>(fallback);
    }, [&](auto id) {
        id(field) = std::forward<Default>(fallback);
    });
    return stream;
}

} // namespace Serialization

#include "Serialization/AutoVariable.inl"
