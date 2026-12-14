#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnitReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion> {
public:
    // Linux XP2 RVA 0x2ce39f0
    static const char* GetTypeName() { return "Unit::Religion"; }
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lSetReligionType(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce5f50
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lGetReligiousStrength(lua_State * L);
    static int32_t lChangeReligiousStrength(lua_State * L);
    static int32_t lGetReligionType(lua_State * L);
    static int32_t lGetSpreadCharges(lua_State * L);
    static int32_t lChangeSpreadCharges(lua_State * L);
    static int32_t lGetReligiousHealCharges(lua_State * L);
    static int32_t lChangeReligiousHealCharges(lua_State * L);
    static int32_t lGetNWDeferredCharges(lua_State * L);
    static int32_t lChangeNWDeferredCharges(lua_State * L);
    static int32_t lGetInitiationYield(lua_State * L);
    static int32_t lSetInitiationYield(lua_State * L);
    static int32_t lGetInitiationAmount(lua_State * L);
    static int32_t lSetInitiationAmount(lua_State * L);
    static int32_t lGetEvictPercent(lua_State * L);
    static int32_t lSetEvictPercent(lua_State * L);
    static int32_t lChangeEvictPercent(lua_State * L);
    static int32_t lGetForeignSpreadModifier(lua_State * L);
    static int32_t lSetForeignSpreadModifier(lua_State * L);
    static int32_t lChangeForeignSpreadModifier(lua_State * L);
    static int32_t lIsConvertsBarbarians(lua_State * L);
    static int32_t lSetConvertsBarbarians(lua_State * L);
    static int32_t lIsNoForeignSpread(lua_State * L);
    static int32_t lSetNoForeignSpread(lua_State * L);
    static int32_t lIsRelicUponDeath(lua_State * L);
    static int32_t lSetRelicUponDeath(lua_State * L);
};

} // namespace GameCore::Lua
