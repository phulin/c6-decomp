#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IFreeCities : public GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance> {
public:
    // XP2 declaration 0x2cb2330
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cb2450
    static int32_t lGetLocation(lua_State * L);
    // XP2 declaration 0x2cb2480
    static int32_t lGetPlot(lua_State * L);
public:
    // Linux XP2 RVA 0x2cb24f0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cb2500
    static int32_t lGetIndex(lua_State * L);
    // XP2 declaration 0x2cb2510
    static int32_t lGetX(lua_State * L);
    // XP2 declaration 0x2cb2520
    static int32_t lGetY(lua_State * L);
    // XP2 declaration 0x2cb2530
    static int32_t lGetUrbanDefenses(lua_State * L);
public:
    // Linux XP2 RVA 0x2cb2710
    static const char* GetTypeName() { return "FreeCities"; }
};

} // namespace GameCore::Lua
