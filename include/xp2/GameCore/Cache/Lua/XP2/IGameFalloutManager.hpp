#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IGameFalloutManager.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IGameFalloutManager : public GameCore::Cache::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x28121e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2812250
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2812320
    // DWARF: static int32 lGetReactorAge(lua_State * L);
    static int32_t lGetReactorAge(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2812380
    // DWARF: static int32 lGetReactorAccidentThreshold(lua_State * L);
    static int32_t lGetReactorAccidentThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28123e0
    // DWARF: static int32 lGetReactorByIndex(lua_State * L);
    static int32_t lGetReactorByIndex(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2812630
    IGameFalloutManager();
protected:
    // XP2 declaration 0x2812650
    // DWARF: static int32 lGetReactorCount(lua_State * L);
    static int32_t lGetReactorCount(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP2
