#include "GameCore/Interfaces/IPlayerDistricts1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8f520
IPlayerDistricts1::IPlayerDistricts1() = default;

// Linux XP2 RVA 0x2c8f540
::Types::GUID IPlayerDistricts1::GetInterfaceId() {
    return {0xb62c440b, 0xc44d, 0x4bba,
            {0xa7, 0x22, 0x7c, 0xdf, 0x58, 0xcd, 0x84, 0x59}};
}

} // namespace GameCore::Interfaces
