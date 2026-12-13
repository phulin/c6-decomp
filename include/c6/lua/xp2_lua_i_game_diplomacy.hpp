#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IGameDiplomacy
namespace GameCore::Lua::XP2 {
class IGameDiplomacy : public GameCore::Lua::IGameDiplomacy {
public:
    // XP2 declaration 0x2ceb6c0
    IGameDiplomacy();
    // XP2 declaration 0x2ceb120
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceb190
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2ceb230
    static int32 lGetGrievanceLogEntries(lua_State * L);
    // XP2 declaration 0x2ceb5a0
    static int32 lGetGrievanceChangePerTurn(lua_State * L);
    // XP2 declaration 0x2ceb600
    static int32 lGetGrievanceChangeTooltip(lua_State * L);
};
}
#endif // XP2 scaffold
