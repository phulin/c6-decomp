#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IGame
namespace GameCore::Cache::Lua::XP2 {
class IGame : public GameCore::Cache::Lua::XP1::IGame {
public:
    // XP2 declaration 0x2812740
    IGame();
    // XP2 declaration 0x2812670
    static void Register(lua_State * L);
    // XP2 declaration 0x28126e0
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x2812700
    static int32 lGetWorldCongress(lua_State * L);
};
}
#endif // XP2 scaffold
