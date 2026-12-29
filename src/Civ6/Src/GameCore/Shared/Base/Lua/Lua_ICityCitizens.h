#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Citizens; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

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
