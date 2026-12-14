#include "GameCore/Interfaces/IPlayerDiplomacy1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8f130
IPlayerDiplomacy1::IPlayerDiplomacy1() = default;

// Linux XP2 RVA 0x2c8f170
::Types::GUID IPlayerDiplomacy1::GetInterfaceId() {
    return {0x3cb43b23, 0x5f6e, 0x4a5d,
            {0x80, 0x0d, 0x4f, 0x6f, 0xf3, 0x53, 0x81, 0x02}};
}

} // namespace GameCore::Interfaces
