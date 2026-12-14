#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IGameFalloutManager.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGameFalloutManager : public GameCore::Cache::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x28121e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2812250
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2812320
    static int32_t lGetReactorAge(lua_State * L);
    // XP2 declaration 0x2812380
    static int32_t lGetReactorAccidentThreshold(lua_State * L);
    // XP2 declaration 0x28123e0
    static int32_t lGetReactorByIndex(lua_State * L);
public:
    // XP2 declaration 0x2812630
    IGameFalloutManager();
protected:
    // XP2 declaration 0x2812650
    static int32_t lGetReactorCount(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
