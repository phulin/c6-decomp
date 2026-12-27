#include "GameCore/Interfaces/IPlayerReligion1.hpp"
#include "GameCore/PlayerReligion/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IPlayerReligion1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c90310
::Types::GUID IPlayerReligion1::GetInterfaceId() {
    return {0x286f6972, 0x1f1a, 0x4670,
            {0xa3, 0x9e, 0x3e, 0x2d, 0x50, 0x56, 0x89, 0x26}};
}

} // namespace GameCore::Interfaces
