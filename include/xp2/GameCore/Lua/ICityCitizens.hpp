#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class ICityCitizens : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::ICityCitizens, GameCore::City::Citizens">> {
public:
    // XP2 declaration 0x2ca3090
    static const char * GetTypeName();
    // XP2 declaration 0x2ca4430
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2ca44f0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca4500
    // DWARF: static int32 lIsYieldFavored(lua_State * L);
    static int32_t lIsYieldFavored(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4510
    // DWARF: static int32 lIsYieldDisfavored(lua_State * L);
    static int32_t lIsYieldDisfavored(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4520
    // DWARF: static int32 lSetFavoredYield(lua_State * L);
    static int32_t lSetFavoredYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4530
    // DWARF: static int32 lSetDisfavoredYield(lua_State * L);
    static int32_t lSetDisfavoredYield(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
