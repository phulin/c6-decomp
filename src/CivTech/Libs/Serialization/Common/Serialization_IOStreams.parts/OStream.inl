#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include <type_traits>

namespace Serialization {
template<class T> void C6WriteOther(OStream&, const T&);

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
    Put(data, C6WriteKind<T>());
    return *this;
}

} // namespace Serialization
