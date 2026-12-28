#include "GameCore/Cache/Governor/Instance.hpp"
#include "auto/GameCore/HashID.inl"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/IGovernor.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/IPlayerGovernors.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerGovernors.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3a10
void IPlayerGovernors::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a4b50
const char * IPlayerGovernors::GetTypeName() { return "CachePlayerGovernors"; }

// Linux XP2 RVA 0x27a39a0
void IPlayerGovernors::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IPlayerGovernors.cpp",
            32, 51, 0) IPlayerGovernors());
    }
}

// Linux XP2 RVA 0x27a3a20
void IPlayerGovernors::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetGovernorPoints, 0, "lGetGovernorPoints", 0);
    lua_setfield(L, t, "GetGovernorPoints");
    hks_pushnamedcclosure(L, lCanAppoint, 0, "lCanAppoint", 0);
    lua_setfield(L, t, "CanAppoint");
    hks_pushnamedcclosure(L, lCanAppointGovernor, 0, "lCanAppointGovernor", 0);
    lua_setfield(L, t, "CanAppointGovernor");
    hks_pushnamedcclosure(L, lCanEverAppointGovernor, 0, "lCanEverAppointGovernor", 0);
    lua_setfield(L, t, "CanEverAppointGovernor");
    hks_pushnamedcclosure(L, lCanPromote, 0, "lCanPromote", 0);
    lua_setfield(L, t, "CanPromote");
    hks_pushnamedcclosure(L, lGetGovernorPointsSpent, 0, "lGetGovernorPointsSpent", 0);
    lua_setfield(L, t, "GetGovernorPointsSpent");
    hks_pushnamedcclosure(L, lHasGovernor, 0, "lHasGovernor", 0);
    lua_setfield(L, t, "HasGovernor");
    hks_pushnamedcclosure(L, lIsGovernorEstablished, 0, "lIsGovernorEstablished", 0);
    lua_setfield(L, t, "IsGovernorEstablished");
    hks_pushnamedcclosure(L, lGetAssignedGovernor, 0, "lGetAssignedGovernor", 0);
    lua_setfield(L, t, "GetAssignedGovernor");
    hks_pushnamedcclosure(L, lGetAssignedCity, 0, "lGetAssignedCity", 0);
    lua_setfield(L, t, "GetAssignedCity");
    hks_pushnamedcclosure(L, lGetGovernor, 0, "lGetGovernor", 0);
    lua_setfield(L, t, "GetGovernor");
    hks_pushnamedcclosure(L, lGetGovernorList, 0, "lGetGovernorList", 0);
    lua_setfield(L, t, "GetGovernorList");
    hks_pushnamedcclosure(L, lGetTurnsToEstablish, 0, "lGetTurnsToEstablish", 0);
    lua_setfield(L, t, "GetTurnsToEstablish");
    hks_pushnamedcclosure(L, lGetBaseTurnsUntilEstablished, 0, "lGetBaseTurnsUntilEstablished", 0);
    lua_setfield(L, t, "GetBaseTurnsUntilEstablished");
    hks_pushnamedcclosure(L, lCanAssignGovernor, 0, "lCanAssignGovernor", 0);
    lua_setfield(L, t, "CanAssignGovernor");
    hks_pushnamedcclosure(L, lCanPromoteGovernor, 0, "lCanPromoteGovernor", 0);
    lua_setfield(L, t, "CanPromoteGovernor");
    hks_pushnamedcclosure(L, lCanEarnPromotion, 0, "lCanEarnPromotion", 0);
    lua_setfield(L, t, "CanEarnPromotion");
    hks_pushnamedcclosure(L, lHasTitleBeenConsidered, 0, "lHasTitleBeenConsidered", 0);
    lua_setfield(L, t, "HasTitleBeenConsidered");
    hks_pushnamedcclosure(L, lSetTitleConsidered, 0, "lSetTitleConsidered", 0);
    lua_setfield(L, t, "SetTitleConsidered");
    hks_pushnamedcclosure(L, lGetSecretSociety, 0, "lGetSecretSociety", 0);
    lua_setfield(L, t, "GetSecretSociety");
    hks_pushnamedcclosure(L, lIsAwareOfSecretSociety, 0, "lIsAwareOfSecretSociety", 0);
    lua_setfield(L, t, "IsAwareOfSecretSociety");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4440
int32 IPlayerGovernors::lCanAppoint(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::CanAppoint);
}

// Linux XP2 RVA 0x27a4450
int32 IPlayerGovernors::lCanPromote(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::CanPromote);
}

// Linux XP2 RVA 0x27a4470
int32 IPlayerGovernors::lGetBaseTurnsUntilEstablished(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetBaseTurnsUntilEstablished);
}

// Linux XP2 RVA 0x27a4430
int32 IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetGovernorPoints);
}

// Linux XP2 RVA 0x27a4460
int32 IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::GetGovernorPointsSpent);
}

// Linux XP2 RVA 0x27a4480
int32 IPlayerGovernors::lHasTitleBeenConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::HasTitleBeenConsidered);
}

// Linux XP2 RVA 0x27a4490
int32 IPlayerGovernors::lSetTitleConsidered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Governors::SetTitleConsidered);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3e90
int32 IPlayerGovernors::lHasGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4360
int32 IPlayerGovernors::lCanEarnPromotion(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    lua_pushboolean(L, instance->GetGovernor(GameCore::HashID(typeHash)) && instance->CanEarnPromotion(GameCore::HashID(typeHash), GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 3))));
    return 1;
}

// Linux XP2 RVA 0x27a4140
int32 IPlayerGovernors::lGetTurnsToEstablish(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    lua_pushinteger(L, (typeHash != 0 ? instance->GetTurnsToEstablish(GameCore::HashID(typeHash)) : -1));
    return 1;
}

// Linux XP2 RVA 0x27a3ef0
int32 IPlayerGovernors::lIsGovernorEstablished(lua_State * L) {
    GetInstance(L, 1, true);
    auto* instance = GameCore::Cache::Lua::IGovernor::GetInstance(L, 2, true);
    lua_pushboolean(L, instance && instance->IsEstablished());
    return 1;
}

} // namespace GameCore::Cache::Lua
