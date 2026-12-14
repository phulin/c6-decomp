#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityCulture : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture> {
public:
    // Linux XP2 RVA 0x2773e80
    static const char* GetTypeName() { return "CacheCityCulture"; }
    // XP2 declaration 0x2779c60
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2779cd0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2779ce0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2779e30
    static int32_t lGetCity(lua_State * L);
public:
    // XP2 declaration 0x2779e60
    ICityCulture();
protected:
    // XP2 declaration 0x2779e80
    static int32_t lGetTurnsUntilExpansion(lua_State * L);
    // XP2 declaration 0x2779e90
    static int32_t lGetNextPlotCultureCost(lua_State * L);
    // XP2 declaration 0x2779ea0
    static int32_t lGetNextPlot(lua_State * L);
    // XP2 declaration 0x2779eb0
    static int32_t lGetCurrentCulture(lua_State * L);
    // XP2 declaration 0x2779ec0
    static int32_t lGetCultureYield(lua_State * L);
    // XP2 declaration 0x2779ed0
    static int32_t lGetTourism(lua_State * L);
};

} // namespace GameCore::Cache::Lua
