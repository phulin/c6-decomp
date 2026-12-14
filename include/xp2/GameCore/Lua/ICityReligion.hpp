#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class ICityReligion : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::ICityReligion, GameCore::City::Religion">> {
public:
    // XP2 declaration 0x2ca5f60
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ca60d0
    // DWARF: static int32 lGetNumFollowers(lua_State * L);
    static int32_t lGetNumFollowers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6120
    // DWARF: static int32 lAddOneFollower(lua_State * L);
    static int32_t lAddOneFollower(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6160
    // DWARF: static int32 lSetAllCityToReligion(lua_State * L);
    static int32_t lSetAllCityToReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca61a0
    // DWARF: static int32 lAddReligiousPressure(lua_State * L);
    static int32_t lAddReligiousPressure(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6230
    // DWARF: static int32 lRemoveOtherReligions(lua_State * L);
    static int32_t lRemoveOtherReligions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca62a0
    // DWARF: static int32 lRemovePressureOneReligion(lua_State * L);
    static int32_t lRemovePressureOneReligion(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca6320
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6330
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca6340
    // DWARF: static int32 lGetMajorityReligion(lua_State * L);
    static int32_t lGetMajorityReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca6350
    // DWARF: static int32 lGetActivePantheon(lua_State * L);
    static int32_t lGetActivePantheon(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
