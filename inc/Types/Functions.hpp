#pragma once

#include "Libraries.hpp"

#include "Types/GUID.hpp"

namespace Types {

// XP2 declaration 0x290d800
bool operator!=(::Types::GUID firstGUID, ::Types::GUID secondGUID);
// XP2 declaration 0x24249f0
bool operator<(::Types::GUID firstGUID, ::Types::GUID secondGUID);
// XP2 declaration 0x24249a0
bool operator==(::Types::GUID firstGUID, ::Types::GUID secondGUID);

} // namespace Types
