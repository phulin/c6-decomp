#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCulture.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP1 {

class IPlayerCulture : private GameCore::Lua::IPlayerCulture {
public:
    // XP2 declaration 0x2ceaad0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceab40
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceaba0
    static int32 lGetPolicyToUnlock(lua_State * L);
};

} // namespace GameCore::Lua::XP1
