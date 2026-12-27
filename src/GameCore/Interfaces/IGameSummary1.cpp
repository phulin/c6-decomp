#include "GameCore/Interfaces/IGameSummary1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IGameSummary1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c891a0
::Types::GUID IGameSummary1::GetInterfaceId() {
    return {0x751fa60f, 0x4805, 0x4252,
            {0x9f, 0x9d, 0x62, 0xaa, 0x2d, 0xd6, 0xde, 0x4c}};
}

} // namespace GameCore::Interfaces
