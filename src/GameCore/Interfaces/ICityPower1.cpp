#include "GameCore/Interfaces/ICityPower1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7c370
ICityPower1::ICityPower1() = default;

// Linux XP2 RVA 0x2c7c390
::Types::GUID ICityPower1::GetInterfaceId() {
    return {0x33409f3d, 0x6912, 0x4830,
            {0x9b, 0x59, 0x2e, 0xe2, 0xaa, 0x68, 0x0c, 0x02}};
}

} // namespace GameCore::Interfaces
