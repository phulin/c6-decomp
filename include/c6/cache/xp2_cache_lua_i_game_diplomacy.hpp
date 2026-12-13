#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IGameDiplomacy
namespace GameCore::Cache::Lua::XP2 {
class IGameDiplomacy : public GameCore::Cache::Lua::XP1::IGameDiplomacy {
public:
    // XP2 declaration 0x2812f50
    IGameDiplomacy();
    // XP2 declaration 0x28129b0
    static void Register(lua_State * L);
    // XP2 declaration 0x2812a20
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2812ac0
    static int32 lGetGrievanceLogEntries(lua_State * L);
    // XP2 declaration 0x2812e30
    static int32 lGetGrievanceChangePerTurn(lua_State * L);
    // XP2 declaration 0x2812e90
    static int32 lGetGrievanceChangeTooltip(lua_State * L);
};
}
#endif // XP2 scaffold
