#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnitReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion> {
public:
    // Linux XP2 RVA 0x2ce39f0
    static const char* GetTypeName() { return "Unit::Religion"; }
    // XP2 declaration 0x2ce5a70
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ce5f00
    static int32_t lSetReligionType(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce5f50
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2ce5f60
    static int32_t lGetReligiousStrength(lua_State * L);
    // XP2 declaration 0x2ce5f70
    static int32_t lChangeReligiousStrength(lua_State * L);
    // XP2 declaration 0x2ce5f80
    static int32_t lGetReligionType(lua_State * L);
    // XP2 declaration 0x2ce5f90
    static int32_t lGetSpreadCharges(lua_State * L);
    // XP2 declaration 0x2ce5fa0
    static int32_t lChangeSpreadCharges(lua_State * L);
    // XP2 declaration 0x2ce5fb0
    static int32_t lGetReligiousHealCharges(lua_State * L);
    // XP2 declaration 0x2ce5fc0
    static int32_t lChangeReligiousHealCharges(lua_State * L);
    // XP2 declaration 0x2ce5fd0
    static int32_t lGetNWDeferredCharges(lua_State * L);
    // XP2 declaration 0x2ce5fe0
    static int32_t lChangeNWDeferredCharges(lua_State * L);
    // XP2 declaration 0x2ce5ff0
    static int32_t lGetInitiationYield(lua_State * L);
    // XP2 declaration 0x2ce6000
    static int32_t lSetInitiationYield(lua_State * L);
    // XP2 declaration 0x2ce6010
    static int32_t lGetInitiationAmount(lua_State * L);
    // XP2 declaration 0x2ce6020
    static int32_t lSetInitiationAmount(lua_State * L);
    // XP2 declaration 0x2ce6030
    static int32_t lGetEvictPercent(lua_State * L);
    // XP2 declaration 0x2ce6040
    static int32_t lSetEvictPercent(lua_State * L);
    // XP2 declaration 0x2ce6050
    static int32_t lChangeEvictPercent(lua_State * L);
    // XP2 declaration 0x2ce6060
    static int32_t lGetForeignSpreadModifier(lua_State * L);
    // XP2 declaration 0x2ce6070
    static int32_t lSetForeignSpreadModifier(lua_State * L);
    // XP2 declaration 0x2ce6080
    static int32_t lChangeForeignSpreadModifier(lua_State * L);
    // XP2 declaration 0x2ce6090
    static int32_t lIsConvertsBarbarians(lua_State * L);
    // XP2 declaration 0x2ce60a0
    static int32_t lSetConvertsBarbarians(lua_State * L);
    // XP2 declaration 0x2ce60b0
    static int32_t lIsNoForeignSpread(lua_State * L);
    // XP2 declaration 0x2ce60c0
    static int32_t lSetNoForeignSpread(lua_State * L);
    // XP2 declaration 0x2ce60d0
    static int32_t lIsRelicUponDeath(lua_State * L);
    // XP2 declaration 0x2ce60e0
    static int32_t lSetRelicUponDeath(lua_State * L);
};

} // namespace GameCore::Lua
