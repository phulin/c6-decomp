#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityCitizens
namespace GameCore::Cache::Lua {
class ICityCitizens : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens> {
public:
    // XP2 declaration 0x27768f0
    ICityCitizens();
    // XP2 declaration 0x2776740
    static void Register(lua_State * L);
    // XP2 declaration 0x27767c0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x27767b0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e40
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2776860
    static int32 lIsPlotWorked(lua_State * L);
    // XP2 declaration 0x2776910
    static int32 lIsFavoredYield(lua_State * L);
    // XP2 declaration 0x2776920
    static int32 lIsDisfavoredYield(lua_State * L);
};
}
#endif // XP2 scaffold
