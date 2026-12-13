#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP1::IPlayerManager
namespace GameCore::Lua::XP1 {
class IPlayerManager : public GameCore::Lua::IPlayerManager {
public:
    // XP2 declaration 0x2cead30
    IPlayerManager();
    // XP2 declaration 0x2ceac20
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceac90
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x2ceacd0
    static int32 lGetFreeCitiesPlayer(lua_State * L);
    // XP2 declaration 0x2cead00
    static int32 lGetFreeCitiesPlayerID(lua_State * L);
};
}
#endif // XP2 scaffold
