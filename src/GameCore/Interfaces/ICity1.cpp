#include "GameCore/Interfaces/ICity1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7a480
ICity1::ICity1() = default;

// Linux XP2 RVA 0x2c7a4a0
::Types::GUID ICity1::GetInterfaceId() {
    return {0x3036f817, 0x61d4, 0x46b3,
            {0x98, 0xd9, 0x6b, 0x27, 0xef, 0x3f, 0x65, 0xfe}};
}

} // namespace GameCore::Interfaces
