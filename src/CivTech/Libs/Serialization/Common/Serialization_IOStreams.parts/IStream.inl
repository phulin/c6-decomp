#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"

namespace Serialization {
template<class T> void C6ReadOther(IStream&, T&);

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
#ifdef C6_LENIENT
    C6If(C6Bool<std::is_arithmetic<T>::value>(), [&](auto id) { this->ReadObject(id(data)); }, [&](auto id) { C6ReadOther(*this, id(data)); });
#else
    ReadObject(data);
#endif
    return *this;
}

} // namespace Serialization
