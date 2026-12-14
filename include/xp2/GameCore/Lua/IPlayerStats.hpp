#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerStats : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerStats, GameCore::Player::Stats">> {
public:
    // XP2 declaration 0x2cd6240
    static const char * GetTypeName();
    // XP2 declaration 0x2cdc5a0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc610
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc620
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cdc820
    // DWARF: static int32 lGetNumCitiesFollowingReligion(lua_State * L);
    static int32_t lGetNumCitiesFollowingReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc860
    // DWARF: static int32 lGetNumFollowers(lua_State * L);
    static int32_t lGetNumFollowers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc8a0
    // DWARF: static int32 lGetNumForeignCitiesFollowingReligion(lua_State * L);
    static int32_t lGetNumForeignCitiesFollowingReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc8e0
    // DWARF: static int32 lGetNumForeignFollowers(lua_State * L);
    static int32_t lGetNumForeignFollowers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc920
    // DWARF: static int32 lGetNumDistrictsFollowingReligion(lua_State * L);
    static int32_t lGetNumDistrictsFollowingReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc970
    // DWARF: static int32 lGetNumCitiesFollowingReligionWithWonder(lua_State * L);
    static int32_t lGetNumCitiesFollowingReligionWithWonder(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdc9b0
    IPlayerStats();
protected:
    // XP2 declaration 0x2cdc9d0
    // DWARF: static int32 lGetNumMyCitiesFollowingSpecificReligion(lua_State * L);
    static int32_t lGetNumMyCitiesFollowingSpecificReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc9e0
    // DWARF: static int32 lGetNumBeliefsInReligion(lua_State * L);
    static int32_t lGetNumBeliefsInReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdc9f0
    // DWARF: static int32 lUpdateMaxMeleeStrengthTrained(lua_State * L);
    static int32_t lUpdateMaxMeleeStrengthTrained(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdca00
    // DWARF: static int32 lUpdateMaxRangedStrengthTrained(lua_State * L);
    static int32_t lUpdateMaxRangedStrengthTrained(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdca10
    // DWARF: static int32 lUpdateMaxBombardStrengthTrained(lua_State * L);
    static int32_t lUpdateMaxBombardStrengthTrained(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
