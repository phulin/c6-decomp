#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerCities : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerCities, GameCore::Player::Cities">> {
public:
    // XP2 declaration 0x2cd61f0
    static const char * GetTypeName();
    // XP2 declaration 0x2cd62e0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cd64a0
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6530
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6560
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd65a0
    // DWARF: static int32 lFindID(lua_State * L);
    static int32_t lFindID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd65f0
    // DWARF: static int32 lGetCapitalCity(lua_State * L);
    static int32_t lGetCapitalCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6620
    // DWARF: static int32 lGetOriginalCapitalCity(lua_State * L);
    static int32_t lGetOriginalCapitalCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6650
    // DWARF: static int32 lFindClosest(lua_State * L);
    static int32_t lFindClosest(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6700
    // DWARF: static int32 lCreate(lua_State * L);
    static int32_t lCreate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd67f0
    // DWARF: static int32 lDestroy(lua_State * L);
    static int32_t lDestroy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cd6840
    // DWARF: static int32 lIsValidFoundLocation(lua_State * L);
    static int32_t lIsValidFoundLocation(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd68d0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
