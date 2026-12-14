#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerResources : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources> {
public:
    // Linux XP2 RVA 0x2cd62a0
    static const char* GetTypeName() { return "PlayerResources"; }
    // XP2 declaration 0x2cdc2e0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cdc350
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cdc360
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cdc3d0
    static int32_t lGetResourceAmount(lua_State * L);
    // XP2 declaration 0x2cdc430
    static int32_t lHasResource(lua_State * L);
public:
    // XP2 declaration 0x2cdc4a0
    IPlayerResources();
};

} // namespace GameCore::Lua
