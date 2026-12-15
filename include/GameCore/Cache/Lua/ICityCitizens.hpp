#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityCitizens : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2776860
    static int32_t lIsPlotWorked(lua_State * L);
public:
    ICityCitizens();
protected:
    // XP2 declaration 0x2776910
    static int32_t lIsFavoredYield(lua_State * L);
    // XP2 declaration 0x2776920
    static int32_t lIsDisfavoredYield(lua_State * L);
};

} // namespace GameCore::Cache::Lua
