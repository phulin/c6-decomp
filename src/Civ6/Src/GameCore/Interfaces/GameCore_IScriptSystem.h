#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class ICity1; }
namespace GameCore::Interfaces { class IDistrict1; }
namespace GameCore::Interfaces { class IPlayer1; }
namespace GameCore::Interfaces { class IPlot1; }
namespace GameCore::Interfaces { class IUnit1; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IScriptSystemUtility1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92e30
    static ::Types::GUID GetInterfaceId();
    virtual void RegisterScriptLibraries(lua_State *) = 0;
    virtual void RegisterScriptLibrariesForUI(lua_State *, lua_State *) = 0;
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(lua_State *, int) = 0;
    virtual const GameCore::Interfaces::IPlot1 * GetPlot(lua_State *, int) = 0;
    virtual const GameCore::Interfaces::IUnit1 * GetUnit(lua_State *, int) = 0;
    virtual const GameCore::Interfaces::ICity1 * GetCity(lua_State *, int) = 0;
    virtual const GameCore::Interfaces::IDistrict1 * GetDistrict(lua_State *, int) = 0;
};

inline ::Types::GUID IScriptSystemUtility1::GetInterfaceId() {
    static const ::Types::GUID id = {0xc6d97ecb, 0x78f6, 0x4fff,
            {0x87, 0x77, 0x26, 0x75, 0x49, 0xdd, 0x73, 0xbb}};
    return id;
}
}
