#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/Hash.inl"
#include "au/Serialization/GameCore/WarTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50360
OStream& operator<<(OStream& stream, const GameCore::WarTypes& value) {
    stream << ValidateHash(static_cast<uint>(value), GameCore::Definitions::GetWarDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d503a0
IStream& operator>>(IStream& stream, GameCore::WarTypes& value) {
    uint hash;
    stream >> hash;
    value = static_cast<GameCore::WarTypes>(ValidateHash(hash, GameCore::Definitions::GetWarDefinitions()));
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"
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
