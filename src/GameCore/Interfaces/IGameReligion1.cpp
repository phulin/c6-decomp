#include "GameCore/Interfaces/IGameReligion1.hpp"
#include "GameCore/GameReligion/Reflection/ReligionEntry1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IGameReligion1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c88c20
::Types::GUID IGameReligion1::GetInterfaceId() {
    return {0x9b74f92f, 0xaa18, 0x4ee8,
            {0xa5, 0x8e, 0xbe, 0x4c, 0xa4, 0x55, 0xd5, 0x2e}};
}

} // namespace GameCore::Interfaces
