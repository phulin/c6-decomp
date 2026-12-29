#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

// Linux XP2 RVA 0x20030c0
// Linux XP2 RVA 0x2af3fc0
// Linux XP2 RVA 0x2c729c0
// Linux XP2 RVA 0x2d21800
// Linux XP2 RVA 0x2d22070
// Linux XP2 RVA 0x2d22770
// Linux XP2 RVA 0x2d26e60
// Linux XP2 RVA 0x2d26e80
// Linux XP2 RVA 0x2d28090
// Linux XP2 RVA 0x2d28790
// Linux XP2 RVA 0x2d28c40
// Linux XP2 RVA 0x2d28c60
// Linux XP2 RVA 0x2d28cd0
// Linux XP2 RVA 0x26c36a0
template<class Enum>
void EnumToStream(OStream& out, const Enum& value) {
    C6If(C6Bool<std::is_enum<Enum>::value || std::is_integral<Enum>::value>(), [&](auto id) {
        out << static_cast<int>(id(value));
    }, [&](auto id) {
        // The formation stream passes its archived domain directly (0x293dc90).
        out << static_cast<int>(id(value).get());
    });
}

// Linux XP2 RVA 0x1fe5ca0
// Linux XP2 RVA 0x2af3fe0
// Linux XP2 RVA 0x2c729a0
// Linux XP2 RVA 0x2d21820
// Linux XP2 RVA 0x2d22090
// Linux XP2 RVA 0x2d22790
// Linux XP2 RVA 0x2d26ea0
// Linux XP2 RVA 0x2d26ec0
// Linux XP2 RVA 0x2d280b0
// Linux XP2 RVA 0x2d287b0
// Linux XP2 RVA 0x2d28c80
// Linux XP2 RVA 0x2d28ca0
// Linux XP2 RVA 0x2d28cf0
// Linux XP2 RVA 0x26c36c0
template<class Enum>
void EnumFromStream(IStream& in, Enum& value) {
    int raw;
    in >> raw;
    value = static_cast<Enum>(raw);
}

} // namespace Serialization
