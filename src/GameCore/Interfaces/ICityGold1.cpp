#include "GameCore/Interfaces/ICityGold1.hpp"
#include "GameCore/CityGold/Reflection/Variants1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/ICityGold1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7bc60
::Types::GUID ICityGold1::GetInterfaceId() {
    return {0x3656e9f4, 0x2087, 0x4c54,
            {0x98, 0xa0, 0x3f, 0xc0, 0xec, 0x62, 0xa2, 0xd8}};
}

} // namespace GameCore::Interfaces
