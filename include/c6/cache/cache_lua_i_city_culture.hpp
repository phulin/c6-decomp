#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityCulture
namespace GameCore::Cache::Lua {
class ICityCulture : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture> {
public:
    // XP2 declaration 0x2779e60
    ICityCulture();
    // XP2 declaration 0x2779c60
    static void Register(lua_State * L);
    // XP2 declaration 0x2779ce0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2779cd0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e80
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2779e30
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2779e80
    static int32 lGetTurnsUntilExpansion(lua_State * L);
    // XP2 declaration 0x2779e90
    static int32 lGetNextPlotCultureCost(lua_State * L);
    // XP2 declaration 0x2779ea0
    static int32 lGetNextPlot(lua_State * L);
    // XP2 declaration 0x2779eb0
    static int32 lGetCurrentCulture(lua_State * L);
    // XP2 declaration 0x2779ec0
    static int32 lGetCultureYield(lua_State * L);
    // XP2 declaration 0x2779ed0
    static int32 lGetTourism(lua_State * L);
};
}
#endif // XP2 scaffold
