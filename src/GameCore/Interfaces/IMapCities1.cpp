#include "GameCore/Interfaces/IMapCities1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IMapCities1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8aa90
::Types::GUID IMapCities1::GetInterfaceId() {
    return {0x97063545, 0x7d1e, 0x4c06,
            {0x90, 0xd5, 0x66, 0x15, 0x40, 0xda, 0xa9, 0x66}};
}

} // namespace GameCore::Interfaces
