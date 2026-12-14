#include "GameCore/Interfaces/IPlayerDiplomacy2.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8f150
IPlayerDiplomacy2::IPlayerDiplomacy2() = default;

// Linux XP2 RVA 0x2c8f1a0
::Types::GUID IPlayerDiplomacy2::GetInterfaceId() {
    return {0xc11f2e25, 0x23c0, 0x43ff,
            {0x99, 0x2e, 0x67, 0x27, 0xc0, 0xfd, 0xcb, 0x6e}};
}

} // namespace GameCore::Interfaces
