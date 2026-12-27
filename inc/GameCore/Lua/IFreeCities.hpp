#pragma once

#include "Libraries.hpp"

namespace GameCore::FreeCities { class Instance; }
struct lua_State;

#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IFreeCities : public GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance> {
public:
    // XP2 declaration 0x2cb2330
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cb24f0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb2710
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cb2500
    static int32 lGetIndex(lua_State * L);
    // XP2 declaration 0x2cb2450
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x2cb2510
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x2cb2520
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x2cb2480
    static int32 lGetPlot(lua_State * L);
    // XP2 declaration 0x2cb2530
    static int32 lGetUrbanDefenses(lua_State * L);
};

} // namespace GameCore::Lua
