#include "GameCore/Interfaces/IDefinitions2.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c80c30
IDefinitions2::IDefinitions2() = default;

// Linux XP2 RVA 0x2c80c70
::Types::GUID IDefinitions2::GetInterfaceId() {
    return {0x53a1c1f0, 0x4f86, 0x4b0d,
            {0xa6, 0xd6, 0x9d, 0xff, 0xba, 0x0a, 0xf3, 0x22}};
}

} // namespace GameCore::Interfaces
