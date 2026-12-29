#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uchar.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/word.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uchar.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/word.hpp"
#include <cstddef>
#include <type_traits>
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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
    virtual ~OStream() = default;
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
