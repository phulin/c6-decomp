#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uchar.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/word.hpp"

#include <cstddef>
#include <type_traits>

namespace Platform { class MemoryBuffer; }

namespace Serialization {

// The XP2 destructor, WriteObject overloads and insertion template are
// recorded on the incomplete OStream DIE. The virtual sequence follows
// the Civ6 MemoryOStream table at 0x53cc788. Pure status for slots 2-6
// is inferred from the lack of corresponding OStream exports. Both Write
// overloads return 0 or 1 in EAX. Their exact status type is uncertain.
// 0 number, 1 enum that converts to int, 2 scoped enum, 3 anything else
template<class T> using C6WriteKind = std::integral_constant<int, std::is_enum<T>::value ? (std::is_convertible<T, int>::value ? 1 : 2) : std::is_arithmetic<T>::value ? 0 : 3>;

class OStream {
public:
    // XP2 declaration 0x2a46d30
    virtual ~OStream() {}
    virtual bool IsOpen() const = 0;
    virtual std::size_t GetOffset() const = 0;
    virtual void SetOffset(std::size_t) = 0;
    virtual int Write(const void*, std::size_t) = 0;
    virtual int Write(const Platform::MemoryBuffer&) = 0;
    virtual bool IsMemoryStream() const;

    // XP2 declaration 0x1fcc130
    // XP2 declaration 0x1fcc150
    // XP2 declaration 0x1fe1f90
    // XP2 declaration 0x20e82d0
    // XP2 declaration 0x2144b50
    // XP2 declaration 0x24304d0
    // XP2 declaration 0x24308a0
    // XP2 declaration 0x26c4a00
    // XP2 declaration 0x285e9c0
    // XP2 declaration 0x2add8a0
    // XP2 declaration 0x2bc83d0
    // XP2 declaration 0x2d3c9f0
    // XP2 declaration 0x2d51030
    template<class T>
    OStream& operator<<(const T& kData);

protected:
    template<class T> __forceinline void Put(const T& data, std::integral_constant<int, 0>) { WriteObject(data); }
    template<class T> __forceinline void Put(const T& data, std::integral_constant<int, 1>) { WriteObject(+data); }
    template<class T> __forceinline void Put(const T& data, std::integral_constant<int, 2>) { WriteObject(static_cast<std::underlying_type_t<T>>(data)); }
#ifdef C6_LENIENT
    template<class T> __forceinline void Put(const T& data, std::integral_constant<int, 3>) { C6WriteOther(*this, data); }
#else
    template<class T> __forceinline void Put(const T& data, std::integral_constant<int, 3>) { WriteObject(data); }
#endif
    // XP2 declaration 0x1fe7900
    void WriteObject(const bool& value);
    // XP2 declaration 0x1fcdba0
    void WriteObject(const uint& value);
    // XP2 declaration 0x2bc83f0
    void WriteObject(const char& value);
    // XP2 declaration 0x2635050
    void WriteObject(const uchar& value);
    // XP2 declaration 0x2636790
    void WriteObject(const word& value);
    // XP2 declaration 0x2144b60
    void WriteObject(const int16& value);
    // XP2 declaration 0x1fcdac0
    void WriteObject(const int32& value);
    // XP2 declaration 0x2add8f0
    void WriteObject(const int64& value);
    // Linux Civ6 VA 0x2f68b70
    void WriteObject(const uint64& value);
    // XP2 declaration 0x20e9e30
    void WriteObject(const float& value);
    // XP2 declaration 0x2d51680
    void WriteObject(const double& value);
};

C6_ASSERT(sizeof(OStream) == 0x8);

} // namespace Serialization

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

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"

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
