#pragma once

#include "Serialization/IStream.hpp"

namespace Serialization {

// Linux XP2 RVA 0x1fcc1a0
// Linux XP2 RVA 0x1fcc1c0
// Linux XP2 RVA 0x1fe2000
// Linux XP2 RVA 0x20093f0
// Linux XP2 RVA 0x2144990
// Linux XP2 RVA 0x24304e0
// Linux XP2 RVA 0x2430920
// Linux XP2 RVA 0x2addf90
// Linux XP2 RVA 0x2bc83e0
// Linux XP2 RVA 0x2d51040
template<class T>
IStream& IStream::operator>>(T& data) {
    ReadObject(data);
    return *this;
}

} // namespace Serialization
