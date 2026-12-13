#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP1::IPlayer
namespace GameCore::Lua::XP1 {
class IPlayer : public GameCore::Lua::IPlayer {
public:
    // XP2 declaration 0x2cea840
    IPlayer();
    // XP2 declaration 0x2cea760
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea7d0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2cea810
    static int32 lGetGovernors(lua_State * L);
};
}
#endif // XP2 scaffold
