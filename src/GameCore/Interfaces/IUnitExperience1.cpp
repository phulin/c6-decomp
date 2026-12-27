#include "GameCore/Interfaces/IUnitExperience1.hpp"
#include "GameCore/UnitExperience/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IUnitExperience1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c940b0
::Types::GUID IUnitExperience1::GetInterfaceId() {
    return {0x66f4352d, 0xc96c, 0x40e7,
            {0xad, 0x25, 0xe3, 0x31, 0x74, 0xbf, 0x26, 0x6d}};
}

} // namespace GameCore::Interfaces
