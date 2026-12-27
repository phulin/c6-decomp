#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/IPlayerResources.hpp"
#include "int32.hpp"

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
