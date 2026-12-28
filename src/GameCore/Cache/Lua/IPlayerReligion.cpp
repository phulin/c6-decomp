#include "Lua/Details/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerReligion.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerReligion.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e950
const char * IPlayerReligion::GetTypeName() { return "CachePlayerReligion"; }

// Linux XP2 RVA 0x27a6730
void IPlayerReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a66c0
void IPlayerReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerReligion.cpp",
            27, 51, 0) IPlayerReligion());
    }
}

// Linux XP2 RVA 0x27a6740
void IPlayerReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetFaithYield, 0, "lGetFaithYield", 0);
    lua_setfield(L, t, "GetFaithYield");
    hks_pushnamedcclosure(L, lGetFaithYieldToolTip, 0, "lGetFaithYieldToolTip", 0);
    lua_setfield(L, t, "GetFaithYieldToolTip");
    hks_pushnamedcclosure(L, lGetFaithBalance, 0, "lGetFaithBalance", 0);
    lua_setfield(L, t, "GetFaithBalance");
    hks_pushnamedcclosure(L, lGetReligionTypeCreated, 0, "lGetReligionTypeCreated", 0);
    lua_setfield(L, t, "GetReligionTypeCreated");
    hks_pushnamedcclosure(L, lGetPantheon, 0, "lGetPantheon", 0);
    lua_setfield(L, t, "GetPantheon");
    hks_pushnamedcclosure(L, lCanCreatePantheon, 0, "lCanCreatePantheon", 0);
    lua_setfield(L, t, "CanCreatePantheon");
    hks_pushnamedcclosure(L, lHasReligiousFoundingUnit, 0, "lHasReligiousFoundingUnit", 0);
    lua_setfield(L, t, "HasReligiousFoundingUnit");
    hks_pushnamedcclosure(L, lHasLaunchedInquisition, 0, "lHasLaunchedInquisition", 0);
    lua_setfield(L, t, "HasLaunchedInquisition");
    hks_pushnamedcclosure(L, lGetReligionInMajorityOfCities, 0, "lGetReligionInMajorityOfCities", 0);
    lua_setfield(L, t, "GetReligionInMajorityOfCities");
    hks_pushnamedcclosure(L, lGetNumBeliefsEarned, 0, "lGetNumBeliefsEarned", 0);
    lua_setfield(L, t, "GetNumBeliefsEarned");
    hks_pushnamedcclosure(L, lGetHolyCityID, 0, "lGetHolyCityID", 0);
    lua_setfield(L, t, "GetHolyCityID");
    hks_pushnamedcclosure(L, lCanAfford, 0, "lCanAfford", 0);
    lua_setfield(L, t, "CanAfford");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a6aa0
int32 IPlayerReligion::lCanCreatePantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::CanCreatePantheon);
}

// Linux XP2 RVA 0x27a6a70
int32 IPlayerReligion::lGetFaithBalance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetFaithBalance);
}

// Linux XP2 RVA 0x27a6a50
int32 IPlayerReligion::lGetFaithYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetFaithYield);
}

// Linux XP2 RVA 0x27a6a60
int32 IPlayerReligion::lGetFaithYieldToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetFaithYieldToolTip);
}

// Linux XP2 RVA 0x27a6ae0
int32 IPlayerReligion::lGetNumBeliefsEarned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetNumBeliefsEarned);
}

// Linux XP2 RVA 0x27a6a90
int32 IPlayerReligion::lGetPantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetPantheon);
}

// Linux XP2 RVA 0x27a6ad0
int32 IPlayerReligion::lGetReligionInMajorityOfCities(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetReligionInMajorityOfCities);
}

// Linux XP2 RVA 0x27a6a80
int32 IPlayerReligion::lGetReligionTypeCreated(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::GetReligionTypeCreated);
}

// Linux XP2 RVA 0x27a6ac0
int32 IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::HasLaunchedInquisition);
}

// Linux XP2 RVA 0x27a6ab0
int32 IPlayerReligion::lHasReligiousFoundingUnit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Religion::HasReligiousFoundingUnit);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a69a0
int32 IPlayerReligion::lCanAfford(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->CanAfford(lua_tointeger(L, 2), GameCore::Cache::Lua::Utility::GetTypeHash(L, 3), static_cast<GameCore::MilitaryFormationTypes>((lua_isnumber(L, 4) != 0 ? lua_tointeger(L, 4) : 0))));
    return 1;
}

} // namespace GameCore::Cache::Lua
