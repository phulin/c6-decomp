#include "GameCore/Interfaces/ICityGrowth1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7bdf0
ICityGrowth1::ICityGrowth1() = default;

// Linux XP2 RVA 0x2c7be10
::Types::GUID ICityGrowth1::GetInterfaceId() {
    return {0x2a86b29f, 0x3cee, 0x4ffb,
            {0x99, 0xbe, 0x59, 0x14, 0x39, 0x8b, 0x8d, 0xf8}};
}

} // namespace GameCore::Interfaces
