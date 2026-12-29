#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27866c0
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IFalloutManager.cpp"),
            26, 51, 0) IGameFalloutManager());
    }
}

// Linux XP2 RVA 0x2786740
void IGameFalloutManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetFalloutTurnsRemaining, 0, "lGetFalloutTurnsRemaining", 0);
    lua_setfield(L, t, "GetFalloutTurnsRemaining");
    hks_pushnamedcclosure(L, lHasFallout, 0, "lHasFallout", 0);
    lua_setfield(L, t, "HasFallout");
    hks_pushnamedcclosure(L, lGetFalloutPreventsWork, 0, "lGetFalloutPreventsWork", 0);
    lua_setfield(L, t, "GetFalloutPreventsWork");
    hks_pushnamedcclosure(L, lGetFalloutDamageOverride, 0, "lGetFalloutDamageOverride", 0);
    lua_setfield(L, t, "GetFalloutDamageOverride");
}

// Linux XP2 RVA 0x27868d0
int32 IGameFalloutManager::lGetFalloutPreventsWork(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    int intValue;
    if (GameCore::Cache::Lua::Utility::GetPlotIndex(L, &intValue, 2, 0, nullptr)) {
        result = intValue >= 0 && instance->GetFalloutPreventsWork(intValue);
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2786800
int32 IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    int intValue;
    if (GameCore::Cache::Lua::Utility::GetPlotIndex(L, &intValue, 2, 0, nullptr)) {
        result = (intValue >= 0 ? instance->GetFalloutTurnsRemaining(intValue) : -1);
    } else {
        result = -1;
    }
    lua_pushinteger(L, result);
    return 1;
}

// Linux XP2 RVA 0x2786870
int32 IGameFalloutManager::lHasFallout(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    int intValue;
    if (GameCore::Cache::Lua::Utility::GetPlotIndex(L, &intValue, 2, 0, nullptr)) {
        result = intValue >= 0 && instance->HasFallout(intValue);
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2786730
void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
