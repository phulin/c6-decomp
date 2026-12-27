#include "GameCore/Interfaces/ICityGrowth1.hpp"
#include "GameCore/CityGrowth/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/ICityGrowth1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7be10
::Types::GUID ICityGrowth1::GetInterfaceId() {
    return {0x2a86b29f, 0x3cee, 0x4ffb,
            {0x99, 0xbe, 0x59, 0x14, 0x39, 0x8b, 0x8d, 0xf8}};
}

} // namespace GameCore::Interfaces
