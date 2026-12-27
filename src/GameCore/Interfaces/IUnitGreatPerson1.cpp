#include "GameCore/Interfaces/IUnitGreatPerson1.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IUnitGreatPerson1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c94230
::Types::GUID IUnitGreatPerson1::GetInterfaceId() {
    return {0x301d4f08, 0x49ff, 0x4e1c,
            {0x9b, 0x56, 0xfd, 0xf5, 0xba, 0x88, 0x66, 0xcf}};
}

} // namespace GameCore::Interfaces
