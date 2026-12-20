#include "GameCore/Lua/IPlayerReligion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/Utility/Functions.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6280
const char * IPlayerReligion::GetTypeName() { return "PlayerReligion"; }

// Linux XP2 RVA 0x2cdbf10
void IPlayerReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdbf60
int32 IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    return BasicLuaMethod(L, &Player::Religion::HasLaunchedInquisition);
}

// Linux XP2 RVA 0x2cdbca0
void IPlayerReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetFaithYield, 0, "lGetFaithYield", 0);
    lua_setfield(L, t, "GetFaithYield");
    hks_pushnamedcclosure(L, lGetFaithBalance, 0, "lGetFaithBalance", 0);
    lua_setfield(L, t, "GetFaithBalance");
    hks_pushnamedcclosure(L, lSetFaithBalance, 0, "lSetFaithBalance", 0);
    lua_setfield(L, t, "SetFaithBalance");
    hks_pushnamedcclosure(L, lChangeFaithBalance, 0, "lChangeFaithBalance", 0);
    lua_setfield(L, t, "ChangeFaithBalance");
    hks_pushnamedcclosure(L, lHasLaunchedInquisition, 0, "lHasLaunchedInquisition", 0);
    lua_setfield(L, t, "HasLaunchedInquisition");
    hks_pushnamedcclosure(L, lGetPantheon, 0, "lGetPantheon", 0);
    lua_setfield(L, t, "GetPantheon");
    hks_pushnamedcclosure(L, lCanCreatePantheon, 0, "lCanCreatePantheon", 0);
    lua_setfield(L, t, "CanCreatePantheon");
    hks_pushnamedcclosure(L, lGetReligionInMajorityOfCities, 0, "lGetReligionInMajorityOfCities", 0);
    lua_setfield(L, t, "GetReligionInMajorityOfCities");
    hks_pushnamedcclosure(L, lGetReligionTypeCreated, 0, "lGetReligionTypeCreated", 0);
    lua_setfield(L, t, "GetReligionTypeCreated");
    hks_pushnamedcclosure(L, lSetHolyCity, 0, "lSetHolyCity", 0);
    lua_setfield(L, t, "SetHolyCity");
    hks_pushnamedcclosure(L, lChangeNumBeliefsEarned, 0, "lChangeNumBeliefsEarned", 0);
    lua_setfield(L, t, "ChangeNumBeliefsEarned");
}

// Linux XP2 RVA 0x2cdbf20
int32 IPlayerReligion::lGetFaithYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetFaithYield);
}

// Linux XP2 RVA 0x2cdbf30
int32 IPlayerReligion::lGetFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetFaithBalance);
}

// Linux XP2 RVA 0x2cdbf40
int32 IPlayerReligion::lSetFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::SetFaithBalance);
}

// Linux XP2 RVA 0x2cdbf50
int32 IPlayerReligion::lChangeFaithBalance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::ChangeFaithBalance);
}

// Linux XP2 RVA 0x2cdbf70
int32 IPlayerReligion::lGetPantheon(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetPantheon);
}

// Linux XP2 RVA 0x2cdbf80
int32 IPlayerReligion::lCanCreatePantheon(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::CanCreatePantheon);
}

// Linux XP2 RVA 0x2cdbf90
int32 IPlayerReligion::lGetReligionInMajorityOfCities(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetReligionInMajorityOfCities);
}

// Linux XP2 RVA 0x2cdbfa0
int32 IPlayerReligion::lGetReligionTypeCreated(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::GetReligionTypeCreated);
}

// Linux XP2 RVA 0x2cdbed0
int32 IPlayerReligion::lChangeNumBeliefsEarned(lua_State* L) {
    GetInstance(L, 1, true)->ChangeNumBeliefsEarned(lua_tointeger(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2cdbe90
int32 IPlayerReligion::lSetHolyCity(lua_State* L) {
    GetInstance(L, 1, true)->SetHolyCity(Utility::GetCityInstance(L, 2));
    return 0;
}

} // namespace GameCore::Lua
