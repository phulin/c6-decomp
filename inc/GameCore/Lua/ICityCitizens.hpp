#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Citizens; }
struct lua_State;

#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class ICityCitizens : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens> {
public:
    // XP2 declaration 0x2ca4430
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca44f0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca3090
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca4500
    static int32 lIsYieldFavored(lua_State * L);
    // XP2 declaration 0x2ca4510
    static int32 lIsYieldDisfavored(lua_State * L);
    // XP2 declaration 0x2ca4520
    static int32 lSetFavoredYield(lua_State * L);
    // XP2 declaration 0x2ca4530
    static int32 lSetDisfavoredYield(lua_State * L);
};

} // namespace GameCore::Lua
