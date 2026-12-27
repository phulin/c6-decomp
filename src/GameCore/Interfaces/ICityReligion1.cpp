#include "GameCore/Interfaces/ICityReligion1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/ICityReligion1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7c630
::Types::GUID ICityReligion1::GetInterfaceId() {
    return {0x9abbb582, 0xc22c, 0x4ded,
            {0xa4, 0x16, 0x55, 0x3b, 0x0a, 0xbe, 0xe1, 0x7d}};
}

} // namespace GameCore::Interfaces
