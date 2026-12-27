#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Resources; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IPlayerResources : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources> {
public:
    // XP2 declaration 0x2cdc2e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdc360
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdc350
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd62a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdc3d0
    static int32 lGetResourceAmount(lua_State * L);
    // XP2 declaration 0x2cdc430
    static int32 lHasResource(lua_State * L);
};

} // namespace GameCore::Lua
