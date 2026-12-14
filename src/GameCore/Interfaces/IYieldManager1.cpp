#include "GameCore/Interfaces/IYieldManager1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c94b40
IYieldManager1::IYieldManager1() = default;

// Linux XP2 RVA 0x2c94b60
::Types::GUID IYieldManager1::GetInterfaceId() {
    return {0xfbdad473, 0xe342, 0x4218,
            {0xb4, 0xb7, 0x9e, 0xe4, 0x24, 0x7f, 0x8a, 0x5d}};
}

} // namespace GameCore::Interfaces
