#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerGovernors : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors">> {
public:
    // XP2 declaration 0x2cd9d90
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9e00
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9e10
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2cd9eb0
    IPlayerGovernors();
protected:
    // XP2 declaration 0x2cd9ed0
    // DWARF: static int32 lGetGovernorPoints(lua_State * L);
    static int32_t lGetGovernorPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9ee0
    // DWARF: static int32 lChangeGovernorPoints(lua_State * L);
    static int32_t lChangeGovernorPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9ef0
    // DWARF: static int32 lGetGovernorPointsSpent(lua_State * L);
    static int32_t lGetGovernorPointsSpent(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cda050
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
