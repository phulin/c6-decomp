#include "GameCore/Interfaces/IMap1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8a780
IMap1::IMap1() = default;

// Linux XP2 RVA 0x2c8a7a0
::Types::GUID IMap1::GetInterfaceId() {
    return {0x0391da0d, 0x0158, 0x492b,
            {0xbf, 0x5d, 0xe9, 0x32, 0x82, 0x7f, 0x40, 0x37}};
}

} // namespace GameCore::Interfaces
