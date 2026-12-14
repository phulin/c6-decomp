#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerDistricts : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts">> {
public:
    // XP2 declaration 0x2cd6200
    static const char * GetTypeName();
    // XP2 declaration 0x2cd97a0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9810
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9820
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cd98d0
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9960
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd9990
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd99d0
    // DWARF: static int32 lFindID(lua_State * L);
    static int32_t lFindID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd9a20
    IPlayerDistricts();
};

} // namespace xp2::GameCore::Lua
