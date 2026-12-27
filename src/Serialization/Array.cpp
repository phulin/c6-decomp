#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "uint16.hpp"
#include "uint32.hpp"
#include "au/Serialization/Array.cpp.h"

namespace Serialization {

// XP2 has separate overloads for each primitive type. Keep the read and
// write paths together so all five types use the same on-disk format.
#define READ_PRIMITIVE_ARRAY(T) \
int ReadArray(IStream& in, T* values, size_t capacity) { \
    uint32 count; \
    in >> count; \
    in.Block(); \
    const uint32 limit = static_cast<uint32>(capacity); \
    const uint32 kept = count < limit ? count : limit; \
    if (kept) { \
        in.Read(IStream::ReadRequest(kept * sizeof(T), 16), values, kept * sizeof(T)); \
        in.Block(); \
    } \
    if (count > kept) { \
        uint32 extra = static_cast<uint32>((count - kept) * sizeof(T)); \
        while (extra--) { \
            uchar discarded; \
            in >> discarded; \
        } \
    } \
    return static_cast<int>(count); \
}

// Linux XP2 RVA 0x2d503e0
READ_PRIMITIVE_ARRAY(uint32)
// Linux XP2 RVA 0x2d504c0
READ_PRIMITIVE_ARRAY(int32)
// Linux XP2 RVA 0x2d505a0
READ_PRIMITIVE_ARRAY(uint16)
// Linux XP2 RVA 0x2d50680
READ_PRIMITIVE_ARRAY(int16)
// Linux XP2 RVA 0x2d50760
READ_PRIMITIVE_ARRAY(bool)

#undef READ_PRIMITIVE_ARRAY

#define WRITE_PRIMITIVE_ARRAY(T) \
bool WriteArray(OStream& out, const T* values, size_t count) { \
    out << static_cast<uint32>(count); \
    if (count) out.Write(values, static_cast<uint32>(count * sizeof(T))); \
    return true; \
}

// Linux XP2 RVA 0x2d50830
WRITE_PRIMITIVE_ARRAY(uint32)
// Linux XP2 RVA 0x2d50880
WRITE_PRIMITIVE_ARRAY(int32)
// Linux XP2 RVA 0x2d508d0
WRITE_PRIMITIVE_ARRAY(uint16)
// Linux XP2 RVA 0x2d50920
WRITE_PRIMITIVE_ARRAY(int16)
// Linux XP2 RVA 0x2d50970
WRITE_PRIMITIVE_ARRAY(bool)

#undef WRITE_PRIMITIVE_ARRAY

} // namespace Serialization
