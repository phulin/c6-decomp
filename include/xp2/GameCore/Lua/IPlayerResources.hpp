#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerResources : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerResources, GameCore::Player::Resources">> {
public:
    // XP2 declaration 0x2cd62a0
    static const char * GetTypeName();
    // XP2 declaration 0x2cdc2e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc350
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc360
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cdc3d0
    // DWARF: static int32 lGetResourceAmount(lua_State * L);
    static int32_t lGetResourceAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc430
    // DWARF: static int32 lHasResource(lua_State * L);
    static int32_t lHasResource(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdc4a0
    IPlayerResources();
};

} // namespace xp2::GameCore::Lua
