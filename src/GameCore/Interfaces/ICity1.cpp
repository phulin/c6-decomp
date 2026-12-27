#include "GameCore/Interfaces/ICity1.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Reflection/Constants1.hpp"
#include "GameCore/City/Reflection/Variants1.hpp"
#include "GameCore/Interfaces/ICityBuildQueue1.hpp"
#include "GameCore/Interfaces/ICityBuildings1.hpp"
#include "GameCore/Interfaces/ICityCitizens1.hpp"
#include "GameCore/Interfaces/ICityCulture1.hpp"
#include "GameCore/Interfaces/ICityDistricts1.hpp"
#include "GameCore/Interfaces/ICityGold1.hpp"
#include "GameCore/Interfaces/ICityGrowth1.hpp"
#include "GameCore/Interfaces/ICityPower1.hpp"
#include "GameCore/Interfaces/ICityReligion1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Interfaces/ICity1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7a4a0
::Types::GUID ICity1::GetInterfaceId() {
    return {0x3036f817, 0x61d4, 0x46b3,
            {0x98, 0xd9, 0x6b, 0x27, 0xef, 0x3f, 0x65, 0xfe}};
}

} // namespace GameCore::Interfaces
