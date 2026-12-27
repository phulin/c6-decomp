#pragma once

#include "Serialization/OStream.hpp"
#include <type_traits>

namespace Serialization {

// Linux XP2 RVA 0x1fcc130
// Linux XP2 RVA 0x1fcc150
// Linux XP2 RVA 0x1fe1f90
// Linux XP2 RVA 0x20e82d0
// Linux XP2 RVA 0x2144b50
// Linux XP2 RVA 0x24304d0
// Linux XP2 RVA 0x24308a0
// Linux XP2 RVA 0x26c4a00
// Linux XP2 RVA 0x285e9c0
// Linux XP2 RVA 0x2add8a0
// Linux XP2 RVA 0x2bc83d0
// Linux XP2 RVA 0x2d3c9f0
// Linux XP2 RVA 0x2d51030
template<class T>
OStream& OStream::operator<<(const T& data) {
    C6If(C6Bool<std::is_enum<T>::value && std::is_convertible<T, int>::value>(),
        [&](auto id) { WriteObject(+id(data)); },
        [&](auto id) { C6If(C6Bool<std::is_enum<T>::value>(),
            [&](auto id2) { WriteObject(static_cast<std::underlying_type_t<std::decay_t<decltype(id2(data))>>>(data)); },
            [&](auto id2) { WriteObject(id2(data)); }); });
    return *this;
}

} // namespace Serialization
