#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerUnits.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a98e0
void IPlayerUnits::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IPlayerUnits.cpp)", "Shared/Base/Cache/Cache_Lua_IPlayerUnits.cpp"),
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

// Linux XP2 RVA 0x27a9b60
int32 IPlayerUnits::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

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

// Linux XP2 RVA 0x27a9b30
int32 IPlayerUnits::lMembers(lua_State * L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

} // namespace GameCore::Cache::Lua

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9aa0
int32 IPlayerUnits::lMembersAux(lua_State* L) {
    Player::Units* pkInstance = GetInstance(L, 1, true);
    int index = lua_tointeger(L, 2);

    const Unit::Instance* pkUnit;
    if (index == 0) {
        pkUnit = pkInstance->GetList().BeginIndex(&index);
    } else {
        pkUnit = pkInstance->GetList().NextIndex(&index);
    }

    if (pkUnit) {
        lua_pushinteger(L, index);
        IUnit::Push(L, const_cast<Unit::Instance*>(pkUnit));
        return 2;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9950
void IPlayerUnits::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
