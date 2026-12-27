#include "GameCore/Interfaces/IPlayerGreatPeoplePoints1.hpp"
#include "GameCore/PlayerGreatPeoplePoints/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IPlayerGreatPeoplePoints1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8fbe0
::Types::GUID IPlayerGreatPeoplePoints1::GetInterfaceId() {
    return {0x82f77eb0, 0x13c0, 0x483c,
            {0xb4, 0x73, 0x7e, 0x33, 0x55, 0x7d, 0xd7, 0x86}};
}

} // namespace GameCore::Interfaces
