#include "GameCore/Interfaces/IMapTerrainManager1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8a7f0
::Types::GUID IMapTerrainManager1::GetInterfaceId() {
    return {0x02ab5a84, 0x94a0, 0x4cf9,
            {0xaf, 0xc3, 0xf0, 0xc6, 0x51, 0xa4, 0xd2, 0xe4}};
}

// Linux XP2 RVA 0x2c8bfa0
IMapTerrainManager1::IMapTerrainManager1() = default;

} // namespace GameCore::Interfaces
