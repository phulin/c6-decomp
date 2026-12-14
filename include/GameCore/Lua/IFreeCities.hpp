#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IFreeCities : public GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetLocation(lua_State * L);
    static int32_t lGetPlot(lua_State * L);
public:
    // Linux XP2 RVA 0x2cb24f0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lGetIndex(lua_State * L);
    static int32_t lGetX(lua_State * L);
    static int32_t lGetY(lua_State * L);
    static int32_t lGetUrbanDefenses(lua_State * L);
public:
    // Linux XP2 RVA 0x2cb2710
    static const char* GetTypeName() { return "FreeCities"; }
};

} // namespace GameCore::Lua
