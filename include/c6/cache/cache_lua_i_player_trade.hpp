#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerTrade
namespace GameCore::Cache::Lua {
class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade> {
public:
    // XP2 declaration 0x27a90d0
    IPlayerTrade();
    // XP2 declaration 0x27a8f60
    static void Register(lua_State * L);
    // XP2 declaration 0x27a8fe0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x27a8fd0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e960
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a90f0
    static int32 lGetNumOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x27a9100
    static int32 lGetOutgoingRouteCapacity(lua_State * L);
    // XP2 declaration 0x27a9110
    static int32 lGetLandRangeRefuel(lua_State * L);
    // XP2 declaration 0x27a9120
    static int32 lGetWaterRangeRefuel(lua_State * L);
    // XP2 declaration 0x27a9130
    static int32 lGetInternationalYieldModifier(lua_State * L);
};
}
#endif // XP2 scaffold
