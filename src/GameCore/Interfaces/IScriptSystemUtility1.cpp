#include "GameCore/Interfaces/IScriptSystemUtility1.hpp"
#include "GameCore/Interfaces/ICity1.hpp"
#include "GameCore/Interfaces/IDistrict1.hpp"
#include "GameCore/Interfaces/IPlayer1.hpp"
#include "GameCore/Interfaces/IPlot1.hpp"
#include "GameCore/Interfaces/IUnit1.hpp"
#include "Types/guid_t.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Interfaces/IScriptSystemUtility1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c92e30
::Types::GUID IScriptSystemUtility1::GetInterfaceId() {
    return {0xc6d97ecb, 0x78f6, 0x4fff,
            {0x87, 0x77, 0x26, 0x75, 0x49, 0xdd, 0x73, 0xbb}};
}

} // namespace GameCore::Interfaces
