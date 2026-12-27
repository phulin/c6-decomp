#include "GameCore/Interfaces/IPlayerTechs1.hpp"
#include "GameCore/PlayerTechs/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IPlayerTechs1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c90b70
::Types::GUID IPlayerTechs1::GetInterfaceId() {
    return {0xfb402030, 0x68c7, 0x4c09,
            {0x80, 0xe4, 0xfa, 0xb3, 0x56, 0xac, 0x4c, 0x9d}};
}

} // namespace GameCore::Interfaces
