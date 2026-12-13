#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IGameFalloutManager
namespace GameCore::Cache::Lua::XP2 {
class IGameFalloutManager : public GameCore::Cache::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x2812630
    IGameFalloutManager();
    // XP2 declaration 0x28121e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2812250
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2812320
    static int32 lGetReactorAge(lua_State * L);
    // XP2 declaration 0x2812380
    static int32 lGetReactorAccidentThreshold(lua_State * L);
    // XP2 declaration 0x2812650
    static int32 lGetReactorCount(lua_State * L);
    // XP2 declaration 0x28123e0
    static int32 lGetReactorByIndex(lua_State * L);
};
}
#endif // XP2 scaffold
