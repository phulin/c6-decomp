#include "GameCore/Lua/ICityReligion.hpp"
#include "GameCore/City/Religion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca6320
void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca6330
const char * ICityReligion::GetTypeName() { return "CityReligion"; }

// Linux XP2 RVA 0x2ca5f60
void ICityReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMajorityReligion, 0, "lGetMajorityReligion", 0);
    lua_setfield(L, t, "GetMajorityReligion");
    hks_pushnamedcclosure(L, lGetActivePantheon, 0, "lGetActivePantheon", 0);
    lua_setfield(L, t, "GetActivePantheon");
    hks_pushnamedcclosure(L, lGetNumFollowers, 0, "lGetNumFollowers", 0);
    lua_setfield(L, t, "GetNumFollowers");
    hks_pushnamedcclosure(L, lAddOneFollower, 0, "lAddOneFollower", 0);
    lua_setfield(L, t, "AddOneFollower");
    hks_pushnamedcclosure(L, lSetAllCityToReligion, 0, "lSetAllCityToReligion", 0);
    lua_setfield(L, t, "SetAllCityToReligion");
    hks_pushnamedcclosure(L, lAddReligiousPressure, 0, "lAddReligiousPressure", 0);
    lua_setfield(L, t, "AddReligiousPressure");
    hks_pushnamedcclosure(L, lRemoveOtherReligions, 0, "lRemoveOtherReligions", 0);
    lua_setfield(L, t, "RemoveOtherReligions");
    hks_pushnamedcclosure(L, lRemovePressureOneReligion, 0, "lRemovePressureOneReligion", 0);
    lua_setfield(L, t, "RemovePressureOneReligion");
}

// Linux XP2 RVA 0x2ca60d0
int32 ICityReligion::lGetNumFollowers(lua_State* L) {
    auto* religion = GetInstance(L, 1, true);
    lua_pushinteger(L, religion->GetNumFollowers(ReligionTypes(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2ca6230
int32 ICityReligion::lRemoveOtherReligions(lua_State* L) {
    auto* religion = GetInstance(L, 1, true);
    const auto type = static_cast<ReligionTypes>(lua_tointeger(L, 2));
    const int percent = lua_tointeger(L, 3);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 4));
    religion->RemoveOtherReligions(type, percent, player);
    return 0;
}

} // namespace GameCore::Lua
