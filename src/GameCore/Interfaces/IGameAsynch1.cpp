#include "GameCore/Interfaces/IGameAsynch1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c86e70
IGameAsynch1::IGameAsynch1() = default;

// Linux XP2 RVA 0x2c86e90
::Types::GUID IGameAsynch1::GetInterfaceId() {
    return {0xc20575a9, 0xda08, 0x4ec3,
            {0xaf, 0xb2, 0xf1, 0x6a, 0xe2, 0xbc, 0x34, 0xbd}};
}

} // namespace GameCore::Interfaces
