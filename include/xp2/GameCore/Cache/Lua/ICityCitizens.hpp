#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityCitizens : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens">> {
public:
    // XP2 declaration 0x2773e40
    static const char * GetTypeName();
    // XP2 declaration 0x2776740
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27767b0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27767c0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2776860
    // DWARF: static int32 lIsPlotWorked(lua_State * L);
    static int32_t lIsPlotWorked(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27768f0
    ICityCitizens();
protected:
    // XP2 declaration 0x2776910
    // DWARF: static int32 lIsFavoredYield(lua_State * L);
    static int32_t lIsFavoredYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776920
    // DWARF: static int32 lIsDisfavoredYield(lua_State * L);
    static int32_t lIsDisfavoredYield(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
