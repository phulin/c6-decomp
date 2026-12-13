#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IPlayerDiplomacy
namespace GameCore::Lua::XP2 {
class IPlayerDiplomacy : public GameCore::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x2ceb970
    IPlayerDiplomacy();
    // XP2 declaration 0x2ceb6e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceb750
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2ceb820
    static int32 lGetFavor(lua_State * L);
    // XP2 declaration 0x2ceb870
    static int32 lChangeFavor(lua_State * L);
    // XP2 declaration 0x2ceb8d0
    static int32 lGetFavorPerTurn(lua_State * L);
    // XP2 declaration 0x2ceb990
    static int32 lCalcFavorPerTurnFromAlliances(lua_State * L);
};
}
#endif // XP2 scaffold
