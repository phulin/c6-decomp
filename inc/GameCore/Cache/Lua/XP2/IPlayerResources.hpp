#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IPlayerResources.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerResources : public GameCore::Cache::Lua::IPlayerResources {
public:
    // XP2 declaration 0x2813ad0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813b40
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2813cc0
    static int32 lGetReservedResourceAmount(lua_State * L);
    // XP2 declaration 0x2813d20
    static int32 lIsResourceBanned(lua_State * L);
    // XP2 declaration 0x2813d80
    static int32 lGetResourceAccumulationPerTurn(lua_State * L);
    // XP2 declaration 0x2813de0
    static int32 lGetResourceImportPerTurn(lua_State * L);
    // XP2 declaration 0x2813e40
    static int32 lGetBonusResourcePerTurn(lua_State * L);
    // XP2 declaration 0x2813ea0
    static int32 lGetUnitResourceDemandPerTurn(lua_State * L);
    // XP2 declaration 0x2813f00
    static int32 lGetPowerResourceDemandPerTurn(lua_State * L);
    // XP2 declaration 0x2813f60
    static int32 lGetResourceStockpileCap(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
