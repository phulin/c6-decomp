#include "GameCore/Interfaces/IDefinitions1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c80c10
IDefinitions1::IDefinitions1() = default;

// Linux XP2 RVA 0x2c80c50
::Types::GUID IDefinitions1::GetInterfaceId() {
    return {0x9157dce6, 0x2688, 0x4137,
            {0x88, 0x84, 0xc5, 0x24, 0xf5, 0xac, 0xff, 0xdd}};
}

} // namespace GameCore::Interfaces
