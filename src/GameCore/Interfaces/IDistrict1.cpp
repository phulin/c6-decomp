#include "GameCore/Interfaces/IDistrict1.hpp"
#include "GameCore/District/Reflection/Constants1.hpp"
#include "GameCore/District/Reflection/Variants1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Interfaces/IDistrict1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c85ac0
::Types::GUID IDistrict1::GetInterfaceId() {
    return {0x66c9939b, 0x1248, 0x450c,
            {0x9d, 0x0d, 0xe8, 0x8a, 0x36, 0xc5, 0x1d, 0xd4}};
}

} // namespace GameCore::Interfaces
