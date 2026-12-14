#include "GameCore/Interfaces/ICityBuildQueue1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7ac80
ICityBuildQueue1::ICityBuildQueue1() = default;

// Linux XP2 RVA 0x2c7aca0
::Types::GUID ICityBuildQueue1::GetInterfaceId() {
    return {0xbc215aaa, 0xab5c, 0x4d8b,
            {0xb6, 0x23, 0x9a, 0x1d, 0xab, 0x55, 0x2e, 0xe5}};
}

} // namespace GameCore::Interfaces
