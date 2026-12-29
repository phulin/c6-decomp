#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Platform { class Allocator; }
namespace Platform { class MemoryBuffer; }

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace Serialization {

// Partial DWARF interface. Object layout unknown.
class IStream {
    void ReadObject(uint64& value);
public:
    struct ReadRequest;
    virtual ~IStream() {}
    virtual bool IsOpen() const = 0;
    virtual size_t GetSize() const = 0;
    virtual size_t GetOffset() const = 0;
    virtual void SetOffset(size_t) = 0;
    virtual void Read(const ReadRequest&, ::Platform::Allocator&, bool) = 0;
    virtual void Read(const ReadRequest&, void*, size_t) = 0;
    virtual void Read(const ReadRequest&, ::Platform::MemoryBuffer&, bool) = 0;
    virtual void Block() = 0;
    virtual void Recieve(unsigned int) = 0;
    virtual unsigned int OutstandingRequests() = 0;
    virtual bool IsMemoryStream() const;
    // Civ6 0x396a6f0. XP2 does not call it.
    void Skip(size_t);
    struct ReadRequest {
        // Clang 6 widens this as unsigned. VS2015 uses a signed enum
        // and extends the sentinel to all 64 bits.
        enum { START_AT_CURRENT_OFFSET = 0xffffffff };
        using Callback = fastdelegate::FastDelegate1<::Platform::MemoryBuffer &, void>;
        size_t m_uiStart;
        size_t m_uiSize;
        size_t m_uiAlignment;
        ::Serialization::IStream::ReadRequest::Callback m_Callback;
        // XP2 declaration 0x1fcdb20
        ReadRequest(size_t uiSize, size_t uiAlignment)
            : m_uiStart(static_cast<size_t>(START_AT_CURRENT_OFFSET)), m_uiSize(uiSize), m_uiAlignment(uiAlignment) {}
    };
public:
    // XP2 declaration 0x2d25360
    size_t GetSizeLeft() const;
protected:
    // XP2 declaration 0x1fe81a0
    void ReadObject(bool & value);
    // XP2 declaration 0x1fcdbb0
    void ReadObject(uint & value);
    // XP2 declaration 0x2bc8400
    void ReadObject(char & value);
    // XP2 declaration 0x2635060
    void ReadObject(uchar & value);
    // XP2 declaration 0x26369b0
    void ReadObject(word & value);
    // XP2 declaration 0x21449c0
    void ReadObject(int16 & value);
    // XP2 declaration 0x1fcdad0
    void ReadObject(int32 & value);
    // XP2 declaration 0x2addfe0
    void ReadObject(int64 & value);
    // XP2 declaration 0x2009400
    void ReadObject(float & value);
    // XP2 declaration 0x2d51690
    void ReadObject(double & value);
public:
    // XP2 declaration 0x1fcc1a0
    // XP2 declaration 0x1fcc1c0
    // XP2 declaration 0x1fe2000
    // XP2 declaration 0x20093f0
    // XP2 declaration 0x2144990
    // XP2 declaration 0x24304e0
    // XP2 declaration 0x2430920
    // XP2 declaration 0x2addf90
    // XP2 declaration 0x2bc83e0
    // XP2 declaration 0x2d51040
    template<class MethodT0>
    ::Serialization::IStream & operator>>(MethodT0 & kData);
};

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

inline void IStream::ReadObject(bool& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(uint& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(char& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(uchar& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(word& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(int16& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(int32& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(int64& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(float& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}
namespace Serialization {
inline void IStream::ReadObject(double& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}
}

namespace Serialization {
inline void OStream::WriteObject(const bool& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const uint& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const char& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const uchar& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const word& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const int16& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const int32& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const int64& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const float& value) {
    Write(&value, sizeof(value));
}
}
namespace Serialization {
inline void OStream::WriteObject(const double& value) {
    Write(&value, sizeof(value));
}
}

namespace Serialization {

// Linux XP2 RVA 0x2d25360
inline size_t IStream::GetSizeLeft() const {
    return GetOffset() < GetSize() ? GetSize() - GetOffset() : 0;
}

} // namespace Serialization

namespace Serialization {

// Linux Civ6 VA 0x2f68b70
inline void OStream::WriteObject(const uint64& value) {
    Write(&value, sizeof(value));
}

// Linux Civ6 VA 0x2f68a60
inline void IStream::ReadObject(uint64& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

} // namespace Serialization
