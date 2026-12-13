#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP1::IGame
namespace GameCore::Lua::XP1 {
class IGame : public GameCore::Lua::IGame {
public:
    // XP2 declaration 0x2cea4d0
    IGame();
    // XP2 declaration 0x2cea400
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea470
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x2cea490
    static int32 lGetEras(lua_State * L);
};
}
#endif // XP2 scaffold
