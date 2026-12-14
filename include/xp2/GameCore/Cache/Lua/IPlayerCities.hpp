#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerCities : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities">> {
public:
    // XP2 declaration 0x279e980
    static const char * GetTypeName();
    // XP2 declaration 0x279ec40
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ecb0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ecc0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x279ee50
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279eee0
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ef10
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279ef50
    // DWARF: static int32 lFindID(lua_State * L);
    static int32_t lFindID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279efa0
    // DWARF: static int32 lGetCapitalCity(lua_State * L);
    static int32_t lGetCapitalCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279efd0
    // DWARF: static int32 lGetNextCapturedCity(lua_State * L);
    static int32_t lGetNextCapturedCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279f000
    // DWARF: static int32 lGetFirstRangedAttackCity(lua_State * L);
    static int32_t lGetFirstRangedAttackCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279f030
    // DWARF: static int32 lFindClosest(lua_State * L);
    static int32_t lFindClosest(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x279f0d0
    // DWARF: static int32 lIsCityWithinRange(lua_State * L);
    static int32_t lIsCityWithinRange(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x279f170
    IPlayerCities();
};

} // namespace xp2::GameCore::Cache::Lua
