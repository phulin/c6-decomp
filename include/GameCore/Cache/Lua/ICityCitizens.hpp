#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityCitizens : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens> {
public:
    // Linux XP2 RVA 0x2773e40
    static const char* GetTypeName() { return "CacheCityCitizens"; }
    // XP2 declaration 0x2776740
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27767b0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27767c0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2776860
    static int32_t lIsPlotWorked(lua_State * L);
public:
    // XP2 declaration 0x27768f0
    ICityCitizens();
protected:
    // XP2 declaration 0x2776910
    static int32_t lIsFavoredYield(lua_State * L);
    // XP2 declaration 0x2776920
    static int32_t lIsDisfavoredYield(lua_State * L);
};

} // namespace GameCore::Cache::Lua
