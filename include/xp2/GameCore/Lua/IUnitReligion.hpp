#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IUnitReligion : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">> {
public:
    // XP2 declaration 0x2ce39f0
    static const char * GetTypeName();
    // XP2 declaration 0x2ce5a70
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ce5f00
    // DWARF: static int32 lSetReligionType(lua_State * L);
    static int32_t lSetReligionType(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce5f50
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce5f60
    // DWARF: static int32 lGetReligiousStrength(lua_State * L);
    static int32_t lGetReligiousStrength(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5f70
    // DWARF: static int32 lChangeReligiousStrength(lua_State * L);
    static int32_t lChangeReligiousStrength(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5f80
    // DWARF: static int32 lGetReligionType(lua_State * L);
    static int32_t lGetReligionType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5f90
    // DWARF: static int32 lGetSpreadCharges(lua_State * L);
    static int32_t lGetSpreadCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5fa0
    // DWARF: static int32 lChangeSpreadCharges(lua_State * L);
    static int32_t lChangeSpreadCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5fb0
    // DWARF: static int32 lGetReligiousHealCharges(lua_State * L);
    static int32_t lGetReligiousHealCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5fc0
    // DWARF: static int32 lChangeReligiousHealCharges(lua_State * L);
    static int32_t lChangeReligiousHealCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5fd0
    // DWARF: static int32 lGetNWDeferredCharges(lua_State * L);
    static int32_t lGetNWDeferredCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5fe0
    // DWARF: static int32 lChangeNWDeferredCharges(lua_State * L);
    static int32_t lChangeNWDeferredCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce5ff0
    // DWARF: static int32 lGetInitiationYield(lua_State * L);
    static int32_t lGetInitiationYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6000
    // DWARF: static int32 lSetInitiationYield(lua_State * L);
    static int32_t lSetInitiationYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6010
    // DWARF: static int32 lGetInitiationAmount(lua_State * L);
    static int32_t lGetInitiationAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6020
    // DWARF: static int32 lSetInitiationAmount(lua_State * L);
    static int32_t lSetInitiationAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6030
    // DWARF: static int32 lGetEvictPercent(lua_State * L);
    static int32_t lGetEvictPercent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6040
    // DWARF: static int32 lSetEvictPercent(lua_State * L);
    static int32_t lSetEvictPercent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6050
    // DWARF: static int32 lChangeEvictPercent(lua_State * L);
    static int32_t lChangeEvictPercent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6060
    // DWARF: static int32 lGetForeignSpreadModifier(lua_State * L);
    static int32_t lGetForeignSpreadModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6070
    // DWARF: static int32 lSetForeignSpreadModifier(lua_State * L);
    static int32_t lSetForeignSpreadModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6080
    // DWARF: static int32 lChangeForeignSpreadModifier(lua_State * L);
    static int32_t lChangeForeignSpreadModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6090
    // DWARF: static int32 lIsConvertsBarbarians(lua_State * L);
    static int32_t lIsConvertsBarbarians(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce60a0
    // DWARF: static int32 lSetConvertsBarbarians(lua_State * L);
    static int32_t lSetConvertsBarbarians(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce60b0
    // DWARF: static int32 lIsNoForeignSpread(lua_State * L);
    static int32_t lIsNoForeignSpread(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce60c0
    // DWARF: static int32 lSetNoForeignSpread(lua_State * L);
    static int32_t lSetNoForeignSpread(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce60d0
    // DWARF: static int32 lIsRelicUponDeath(lua_State * L);
    static int32_t lIsRelicUponDeath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce60e0
    // DWARF: static int32 lSetRelicUponDeath(lua_State * L);
    static int32_t lSetRelicUponDeath(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
