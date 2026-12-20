#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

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

} // namespace GameCore::Lua
