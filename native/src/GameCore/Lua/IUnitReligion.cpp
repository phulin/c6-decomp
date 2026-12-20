#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/Utility/Functions.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce39f0
const char * IUnitReligion::GetTypeName() { return "Unit::Religion"; }

// Linux XP2 RVA 0x2ce5f50
void IUnitReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce6090
int32 IUnitReligion::lIsConvertsBarbarians(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::IsConvertsBarbarians);
}

// Linux XP2 RVA 0x2ce60a0
int32 IUnitReligion::lSetConvertsBarbarians(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::SetConvertsBarbarians);
}

// Linux XP2 RVA 0x2ce60b0
int32 IUnitReligion::lIsNoForeignSpread(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::IsNoForeignSpread);
}

// Linux XP2 RVA 0x2ce60c0
int32 IUnitReligion::lSetNoForeignSpread(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::SetNoForeignSpread);
}

// Linux XP2 RVA 0x2ce5a70
void IUnitReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetReligiousStrength, 0, "lGetReligiousStrength", 0);
    lua_setfield(L, t, "GetReligiousStrength");
    hks_pushnamedcclosure(L, lChangeReligiousStrength, 0, "lChangeReligiousStrength", 0);
    lua_setfield(L, t, "ChangeReligiousStrength");
    hks_pushnamedcclosure(L, lGetReligionType, 0, "lGetReligionType", 0);
    lua_setfield(L, t, "GetReligionType");
    hks_pushnamedcclosure(L, lSetReligionType, 0, "lSetReligionType", 0);
    lua_setfield(L, t, "SetReligionType");
    hks_pushnamedcclosure(L, lGetSpreadCharges, 0, "lGetSpreadCharges", 0);
    lua_setfield(L, t, "GetSpreadCharges");
    hks_pushnamedcclosure(L, lChangeSpreadCharges, 0, "lChangeSpreadCharges", 0);
    lua_setfield(L, t, "ChangeSpreadCharges");
    hks_pushnamedcclosure(L, lGetReligiousHealCharges, 0, "lGetReligiousHealCharges", 0);
    lua_setfield(L, t, "GetReligiousHealCharges");
    hks_pushnamedcclosure(L, lChangeReligiousHealCharges, 0, "lChangeReligiousHealCharges", 0);
    lua_setfield(L, t, "ChangeReligiousHealCharges");
    hks_pushnamedcclosure(L, lGetNWDeferredCharges, 0, "lGetNWDeferredCharges", 0);
    lua_setfield(L, t, "GetNWDeferredCharges");
    hks_pushnamedcclosure(L, lChangeNWDeferredCharges, 0, "lChangeNWDeferredCharges", 0);
    lua_setfield(L, t, "ChangeNWDeferredCharges");
    hks_pushnamedcclosure(L, lGetInitiationYield, 0, "lGetInitiationYield", 0);
    lua_setfield(L, t, "GetInitiationYield");
    hks_pushnamedcclosure(L, lSetInitiationYield, 0, "lSetInitiationYield", 0);
    lua_setfield(L, t, "SetInitiationYield");
    hks_pushnamedcclosure(L, lGetInitiationAmount, 0, "lGetInitiationAmount", 0);
    lua_setfield(L, t, "GetInitiationAmount");
    hks_pushnamedcclosure(L, lSetInitiationAmount, 0, "lSetInitiationAmount", 0);
    lua_setfield(L, t, "SetInitiationAmount");
    hks_pushnamedcclosure(L, lGetEvictPercent, 0, "lGetEvictPercent", 0);
    lua_setfield(L, t, "GetEvictPercent");
    hks_pushnamedcclosure(L, lSetEvictPercent, 0, "lSetEvictPercent", 0);
    lua_setfield(L, t, "SetEvictPercent");
    hks_pushnamedcclosure(L, lChangeEvictPercent, 0, "lChangeEvictPercent", 0);
    lua_setfield(L, t, "ChangeEvictPercent");
    hks_pushnamedcclosure(L, lGetForeignSpreadModifier, 0, "lGetForeignSpreadModifier", 0);
    lua_setfield(L, t, "GetForeignSpreadModifier");
    hks_pushnamedcclosure(L, lSetForeignSpreadModifier, 0, "lSetForeignSpreadModifier", 0);
    lua_setfield(L, t, "SetForeignSpreadModifier");
    hks_pushnamedcclosure(L, lChangeForeignSpreadModifier, 0, "lChangeForeignSpreadModifier", 0);
    lua_setfield(L, t, "ChangeForeignSpreadModifier");
    hks_pushnamedcclosure(L, lIsConvertsBarbarians, 0, "lIsConvertsBarbarians", 0);
    lua_setfield(L, t, "IsConvertsBarbarians");
    hks_pushnamedcclosure(L, lSetConvertsBarbarians, 0, "lSetConvertsBarbarians", 0);
    lua_setfield(L, t, "SetConvertsBarbarians");
    hks_pushnamedcclosure(L, lIsNoForeignSpread, 0, "lIsNoForeignSpread", 0);
    lua_setfield(L, t, "IsNoForeignSpread");
    hks_pushnamedcclosure(L, lSetNoForeignSpread, 0, "lSetNoForeignSpread", 0);
    lua_setfield(L, t, "SetNoForeignSpread");
    hks_pushnamedcclosure(L, lIsRelicUponDeath, 0, "lIsRelicUponDeath", 0);
    lua_setfield(L, t, "IsRelicUponDeath");
    hks_pushnamedcclosure(L, lSetRelicUponDeath, 0, "lSetRelicUponDeath", 0);
    lua_setfield(L, t, "SetRelicUponDeath");
}

// Linux XP2 RVA 0x2ce5f60
int32 IUnitReligion::lGetReligiousStrength(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetReligiousStrength);
}

// Linux XP2 RVA 0x2ce5f70
int32 IUnitReligion::lChangeReligiousStrength(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeReligiousStrength);
}

// Linux XP2 RVA 0x2ce5f80
int32 IUnitReligion::lGetReligionType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetReligionType);
}

// Linux XP2 RVA 0x2ce5f90
int32 IUnitReligion::lGetSpreadCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetSpreadCharges);
}

// Linux XP2 RVA 0x2ce5fa0
int32 IUnitReligion::lChangeSpreadCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeSpreadCharges);
}

// Linux XP2 RVA 0x2ce5fb0
int32 IUnitReligion::lGetReligiousHealCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetReligiousHealCharges);
}

// Linux XP2 RVA 0x2ce5fc0
int32 IUnitReligion::lChangeReligiousHealCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeReligiousHealCharges);
}

// Linux XP2 RVA 0x2ce5fd0
int32 IUnitReligion::lGetNWDeferredCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetNWDeferredCharges);
}

// Linux XP2 RVA 0x2ce5fe0
int32 IUnitReligion::lChangeNWDeferredCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeNWDeferredCharges);
}

// Linux XP2 RVA 0x2ce5ff0
int32 IUnitReligion::lGetInitiationYield(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetInitiationYield);
}

// Linux XP2 RVA 0x2ce6000
int32 IUnitReligion::lSetInitiationYield(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetInitiationYield);
}

// Linux XP2 RVA 0x2ce6010
int32 IUnitReligion::lGetInitiationAmount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetInitiationAmount);
}

// Linux XP2 RVA 0x2ce6020
int32 IUnitReligion::lSetInitiationAmount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetInitiationAmount);
}

// Linux XP2 RVA 0x2ce6030
int32 IUnitReligion::lGetEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetEvictPercent);
}

// Linux XP2 RVA 0x2ce6040
int32 IUnitReligion::lSetEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetEvictPercent);
}

// Linux XP2 RVA 0x2ce6050
int32 IUnitReligion::lChangeEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeEvictPercent);
}

// Linux XP2 RVA 0x2ce6060
int32 IUnitReligion::lGetForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetForeignSpreadModifier);
}

// Linux XP2 RVA 0x2ce6070
int32 IUnitReligion::lSetForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetForeignSpreadModifier);
}

// Linux XP2 RVA 0x2ce6080
int32 IUnitReligion::lChangeForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeForeignSpreadModifier);
}

// Linux XP2 RVA 0x2ce60d0
int32 IUnitReligion::lIsRelicUponDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::IsRelicUponDeath);
}

// Linux XP2 RVA 0x2ce60e0
int32 IUnitReligion::lSetRelicUponDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetRelicUponDeath);
}

// Linux XP2 RVA 0x2ce5f00
int32 IUnitReligion::lSetReligionType(lua_State* L) {
    auto* religion = GetInstance(L, 1, true);
    if (religion && lua_gettop(L) >= 2)
        religion->SetReligionType(ReligionTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

} // namespace GameCore::Lua
