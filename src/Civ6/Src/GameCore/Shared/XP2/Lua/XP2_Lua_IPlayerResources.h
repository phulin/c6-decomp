#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerResources.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerResources : public GameCore::Lua::IPlayerResources {
public:
    // XP2 declaration 0x2ceb9f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceba60
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cebaa0
    static int32 lChangeResourceAmount(lua_State * L);
};

} // namespace GameCore::Lua::XP2
