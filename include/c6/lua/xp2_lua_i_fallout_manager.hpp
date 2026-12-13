#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IGameFalloutManager
namespace GameCore::Lua::XP2 {
class IGameFalloutManager : public GameCore::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x2ceb090
    IGameFalloutManager();
    // XP2 declaration 0x2cead60
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceadd0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2ceb0b0
    static int32 lGetReactorCount(lua_State * L);
    // XP2 declaration 0x2ceae40
    static int32 lGetReactorByIndex(lua_State * L);
};
}
#endif // XP2 scaffold
