#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint8.hpp"

namespace Types {

struct guid_t {
    uint32 data1;
    uint16 data2;
    uint16 data3;
    uint8 data4[8];
};

} // namespace Types

namespace Types { struct guid_t; }

namespace Types {

using GUID = ::Types::guid_t;

} // namespace Types

namespace Types {

// XP2 declaration 0x290d800
bool operator!=(::Types::GUID firstGUID, ::Types::GUID secondGUID);
// XP2 declaration 0x24249f0
bool operator<(::Types::GUID firstGUID, ::Types::GUID secondGUID);
// XP2 declaration 0x24249a0
bool operator==(::Types::GUID firstGUID, ::Types::GUID secondGUID);

} // namespace Types
