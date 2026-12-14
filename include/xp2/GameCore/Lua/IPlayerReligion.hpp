#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerReligion : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">> {
public:
    // XP2 declaration 0x2cd6280
    static const char * GetTypeName();
    // XP2 declaration 0x2cdbca0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cdbe90
    // DWARF: static int32 lSetHolyCity(lua_State * L);
    static int32_t lSetHolyCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbed0
    // DWARF: static int32 lChangeNumBeliefsEarned(lua_State * L);
    static int32_t lChangeNumBeliefsEarned(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdbf10
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cdbf20
    // DWARF: static int32 lGetFaithYield(lua_State * L);
    static int32_t lGetFaithYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbf30
    // DWARF: static int32 lGetFaithBalance(lua_State * L);
    static int32_t lGetFaithBalance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbf40
    // DWARF: static int32 lSetFaithBalance(lua_State * L);
    static int32_t lSetFaithBalance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbf50
    // DWARF: static int32 lChangeFaithBalance(lua_State * L);
    static int32_t lChangeFaithBalance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbf60
    // DWARF: static int32 lHasLaunchedInquisition(lua_State * L);
    static int32_t lHasLaunchedInquisition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbf70
    // DWARF: static int32 lGetPantheon(lua_State * L);
    static int32_t lGetPantheon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbf80
    // DWARF: static int32 lCanCreatePantheon(lua_State * L);
    static int32_t lCanCreatePantheon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbf90
    // DWARF: static int32 lGetReligionInMajorityOfCities(lua_State * L);
    static int32_t lGetReligionInMajorityOfCities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdbfa0
    // DWARF: static int32 lGetReligionTypeCreated(lua_State * L);
    static int32_t lGetReligionTypeCreated(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
