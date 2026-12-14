#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerResources.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerResources : public GameCore::Cache::Lua::IPlayerResources {
public:
    // XP2 declaration 0x2813ad0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813b40
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2813cc0
    static int32_t lGetReservedResourceAmount(lua_State * L);
    // XP2 declaration 0x2813d20
    static int32_t lIsResourceBanned(lua_State * L);
    // XP2 declaration 0x2813d80
    static int32_t lGetResourceAccumulationPerTurn(lua_State * L);
    // XP2 declaration 0x2813de0
    static int32_t lGetResourceImportPerTurn(lua_State * L);
    // XP2 declaration 0x2813e40
    static int32_t lGetBonusResourcePerTurn(lua_State * L);
    // XP2 declaration 0x2813ea0
    static int32_t lGetUnitResourceDemandPerTurn(lua_State * L);
    // XP2 declaration 0x2813f00
    static int32_t lGetPowerResourceDemandPerTurn(lua_State * L);
    // XP2 declaration 0x2813f60
    static int32_t lGetResourceStockpileCap(lua_State * L);
public:
    // XP2 declaration 0x2813fc0
    IPlayerResources();
};

} // namespace GameCore::Cache::Lua::XP2
