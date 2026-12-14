#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityCitizens : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens> {
public:
    // Linux XP2 RVA 0x2ca3090
    static const char* GetTypeName() { return "CityCitizens"; }
    // XP2 declaration 0x2ca4430
    static void PushMethods(lua_State * L, int t);
    // Linux XP2 RVA 0x2ca44f0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2ca4500
    static int32_t lIsYieldFavored(lua_State * L);
    // XP2 declaration 0x2ca4510
    static int32_t lIsYieldDisfavored(lua_State * L);
    // XP2 declaration 0x2ca4520
    static int32_t lSetFavoredYield(lua_State * L);
    // XP2 declaration 0x2ca4530
    static int32_t lSetDisfavoredYield(lua_State * L);
};

} // namespace GameCore::Lua
