#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IFalloutManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb15d0
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IFalloutManager.cpp"),
            19, 51, 0) IGameFalloutManager());
    }
}

// Linux XP2 RVA 0x2cb1650
void IGameFalloutManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lAddFallout, 0, "lAddFallout", 0);
    lua_setfield(L, t, "AddFallout");
    hks_pushnamedcclosure(L, lRemoveFallout, 0, "lRemoveFallout", 0);
    lua_setfield(L, t, "RemoveFallout");
    hks_pushnamedcclosure(L, lGetFalloutTurnsRemaining, 0, "lGetFalloutTurnsRemaining", 0);
    lua_setfield(L, t, "GetFalloutTurnsRemaining");
    hks_pushnamedcclosure(L, lSetFalloutTurnsRemaining, 0, "lSetFalloutTurnsRemaining", 0);
    lua_setfield(L, t, "SetFalloutTurnsRemaining");
    hks_pushnamedcclosure(L, lGetFalloutPreventsWork, 0, "lGetFalloutPreventsWork", 0);
    lua_setfield(L, t, "GetFalloutPreventsWork");
    hks_pushnamedcclosure(L, lSetFalloutPreventsWork, 0, "lSetFalloutPreventsWork", 0);
    lua_setfield(L, t, "SetFalloutPreventsWork");
    hks_pushnamedcclosure(L, lHasFallout, 0, "lHasFallout", 0);
    lua_setfield(L, t, "HasFallout");
    hks_pushnamedcclosure(L, lGetFalloutDamageOverride, 0, "lGetFalloutDamageOverride", 0);
    lua_setfield(L, t, "GetFalloutDamageOverride");
    hks_pushnamedcclosure(L, lSetFalloutDamageOverride, 0, "lSetFalloutDamageOverride", 0);
    lua_setfield(L, t, "SetFalloutDamageOverride");
}

// Linux XP2 RVA 0x2cb17f0
int32 IGameFalloutManager::lAddFallout(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const int value = int(lua_tointeger(L, 3));
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 1, nullptr) && plot >= 0)
        manager->AddFallout(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cb1860
int32 IGameFalloutManager::lRemoveFallout(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 0, nullptr) && plot >= 0)
        manager->RemoveFallout(plot);
    return 0;
}

// Linux XP2 RVA 0x2cb18b0
int32 IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 0, nullptr)) {
        if (plot >= 0) {
            lua_pushinteger(L, manager->GetFalloutTurnsRemaining(plot));
            return 1;
        }
    }
    lua_pushinteger(L, -1);
    return 1;
}

// Linux XP2 RVA 0x2cb1920
int32 IGameFalloutManager::lSetFalloutTurnsRemaining(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const int value = int(lua_tointeger(L, 3));
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 1, nullptr) && plot >= 0)
        manager->SetFalloutTurnsRemaining(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cb1990
int32 IGameFalloutManager::lGetFalloutPreventsWork(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 0, nullptr) && plot >= 0)
        lua_pushboolean(L, manager->GetFalloutPreventsWork(plot));
    else
        lua_pushboolean(L, false);
    return 1;
}

// Linux XP2 RVA 0x2cb19f0
int32 IGameFalloutManager::lSetFalloutPreventsWork(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const bool value = lua_toboolean(L, 3) != 0;
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 1, nullptr) && plot >= 0)
        manager->SetFalloutPreventsWork(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cb1a60
int32 IGameFalloutManager::lHasFallout(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 0, nullptr) && plot >= 0)
        lua_pushboolean(L, manager->HasFallout(plot));
    else
        lua_pushboolean(L, false);
    return 1;
}

// Linux XP2 RVA 0x2cb1ac0
int32 IGameFalloutManager::lGetFalloutDamageOverride(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    lua_pushinteger(L, manager->GetFalloutDamageOverride());
    return 1;
}

// Linux XP2 RVA 0x2cb1af0
int32 IGameFalloutManager::lSetFalloutDamageOverride(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    manager->SetFalloutDamageOverride(int(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cb1640
void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
