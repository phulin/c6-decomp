#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerUnits : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerUnits, GameCore::Player::Units">> {
public:
    // XP2 declaration 0x2cd6210
    static const char * GetTypeName();
    // XP2 declaration 0x2cde050
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cde210
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cde2a0
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cde2d0
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cde310
    // DWARF: static int32 lFindID(lua_State * L);
    static int32_t lFindID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cde360
    // DWARF: static int32 lCreate(lua_State * L);
    static int32_t lCreate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cde440
    // DWARF: static int32 lDestroy(lua_State * L);
    static int32_t lDestroy(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cde490
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cde4a0
    // DWARF: static int32 lIsBuildDisabled(lua_State * L);
    static int32_t lIsBuildDisabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cde4b0
    // DWARF: static int32 lSetBuildDisabled(lua_State * L);
    static int32_t lSetBuildDisabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cde4c0
    // DWARF: static int32 lRecomputeCost(lua_State * L);
    static int32_t lRecomputeCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cde4d0
    // DWARF: static int32 lRecomputeAllCosts(lua_State * L);
    static int32_t lRecomputeAllCosts(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
