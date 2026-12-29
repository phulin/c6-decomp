#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerUnits.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerUnits.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a98e0
void IPlayerUnits::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerUnits.cpp"),
            33, 51, 0) IPlayerUnits());
    }
}

// Linux XP2 RVA 0x27a9960
void IPlayerUnits::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lMembersAux, 0, "lMembersAux", 0);
    hks_pushnamedcclosure(L, lMembers, 1, "lMembers", 0);
    lua_setfield(L, t, "Members");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lFindID, 0, "lFindID", 0);
    lua_setfield(L, t, "FindID");
    hks_pushnamedcclosure(L, lGetFirstReadyUnit, 0, "lGetFirstReadyUnit", 0);
    lua_setfield(L, t, "GetFirstReadyUnit");
    hks_pushnamedcclosure(L, lGetNextExtractingArchaeologist, 0, "lGetNextExtractingArchaeologist", 0);
    lua_setfield(L, t, "GetNextExtractingArchaeologist");
    hks_pushnamedcclosure(L, lGetProcessingState, 0, "lGetProcessingState", 0);
    lua_setfield(L, t, "GetProcessingState");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9ba0
int32 IPlayerUnits::lFindID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Lua::IUnit::Push(L, instance->Find(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x27a9bf0
int32 IPlayerUnits::lGetFirstReadyUnit(lua_State * L) {
    GameCore::Cache::Lua::IUnit::Push(L, GetInstance(L, 1, true)->GetFirstReadyUnit());
    return 1;
}

// Linux XP2 RVA 0x27a9c20
int32 IPlayerUnits::lGetNextExtractingArchaeologist(lua_State * L) {
    GameCore::Cache::Lua::IUnit::Push(L, GetInstance(L, 1, true)->GetNextExtractingArchaeologist());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9b60
int32 IPlayerUnits::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9c50
int32 IPlayerUnits::lGetProcessingState(lua_State * L) {
    const auto iD = GetInstance(L, 1, true)->GetParent()->GetID();
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (instance.IsValid(iD)) {
        GameCore::Player::Processor::UnitCounts unitCounts;
        if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
            auto& instance2 = GameCore::Player::Manager::GetInstance();
            GameCore::Player::Processor::GetUnitCounts(instance2.GetPlayer(iD), unitCounts);
            GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        }
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, unitCounts.m_uiTotalUnits);
        lua_setfield(L, -2, "Total");
        lua_pushinteger(L, unitCounts.m_uiNeedsAttentionCount);
        lua_setfield(L, -2, "NeedsAttention");
        lua_pushinteger(L, unitCounts.m_uiCanMoveCount);
        lua_setfield(L, -2, "CanMove");
        lua_pushinteger(L, unitCounts.m_uiAutomatedMoveCount);
        lua_setfield(L, -2, "Automated");
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9b30
int32 IPlayerUnits::lMembers(lua_State * L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"

namespace GameCore::Cache::Lua {

int32 IPlayerUnits::lMembersAux(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    int index = lua_tointeger(L, 2);
    const auto& list = collection->GetList();
    const auto* member = index ? list.NextIndex(&index) : list.BeginIndex(&index);
    if (!member) return 0;
    lua_pushinteger(L, index);
    IUnit::Push(L, const_cast<Unit::Instance*>(member));
    return 2;
}

} // namespace GameCore::Cache::Lua
#endif
