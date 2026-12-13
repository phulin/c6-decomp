#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayer
namespace GameCore::Cache::Lua::XP2 {
class IPlayer : public GameCore::Cache::Lua::XP1::IPlayer {
public:
    // XP2 declaration 0x2813480
    IPlayer();
    // XP2 declaration 0x2813060
    static void Register(lua_State * L);
    // XP2 declaration 0x28130d0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2813360
    static int32 lGetFavor(lua_State * L);
    // XP2 declaration 0x2813390
    static int32 lGetFavorPerTurn(lua_State * L);
    // XP2 declaration 0x28133e0
    static int32 lGetFavorPerTurnToolTip(lua_State * L);
    // XP2 declaration 0x2813450
    static int32 lGetFavorEnteringCongress(lua_State * L);
    // XP2 declaration 0x28131c0
    static int32 lGetAgendasAndVisibilities(lua_State * L);
};
}
#endif // XP2 scaffold
