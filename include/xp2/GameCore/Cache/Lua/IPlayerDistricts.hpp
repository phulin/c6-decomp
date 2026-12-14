#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerDistricts : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts">> {
public:
    // XP2 declaration 0x279e990
    static const char * GetTypeName();
    // XP2 declaration 0x27a3520
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3590
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a35a0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a3650
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a36e0
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3710
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a3750
    // DWARF: static int32 lFindID(lua_State * L);
    static int32_t lFindID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a37a0
    IPlayerDistricts();
};

} // namespace xp2::GameCore::Cache::Lua
