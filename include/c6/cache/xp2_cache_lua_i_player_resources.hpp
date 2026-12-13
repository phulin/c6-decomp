#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerResources
namespace GameCore::Cache::Lua::XP2 {
class IPlayerResources : public GameCore::Cache::Lua::IPlayerResources {
public:
    // XP2 declaration 0x2813fc0
    IPlayerResources();
    // XP2 declaration 0x2813ad0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813b40
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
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
}
#endif // XP2 scaffold
