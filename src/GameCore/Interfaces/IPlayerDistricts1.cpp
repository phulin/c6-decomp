#include "GameCore/Interfaces/IPlayerDistricts1.hpp"
#include "GameCore/Interfaces/IDistrict1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IPlayerDistricts1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8f540
::Types::GUID IPlayerDistricts1::GetInterfaceId() {
    return {0xb62c440b, 0xc44d, 0x4bba,
            {0xa7, 0x22, 0x7c, 0xdf, 0x58, 0xcd, 0x84, 0x59}};
}

} // namespace GameCore::Interfaces
