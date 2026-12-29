#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPortal.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/AreaInstance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPortal.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca7d0
void IMapAreaPortal::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetEntrancePlotIndex, 0, "lGetEntrancePlotIndex", 0);
    lua_setfield(L, t, "GetEntrancePlotIndex");
    hks_pushnamedcclosure(L, lHasEntranceAt, 0, "lHasEntranceAt", 0);
    lua_setfield(L, t, "HasEntranceAt");
    hks_pushnamedcclosure(L, lGetExitCount, 0, "lGetExitCount", 0);
    lua_setfield(L, t, "GetExitCount");
    hks_pushnamedcclosure(L, lGetExitPlotIndex, 0, "lGetExitPlotIndex", 0);
    lua_setfield(L, t, "GetExitPlotIndex");
    hks_pushnamedcclosure(L, lHasExitAt, 0, "lHasExitAt", 0);
    lua_setfield(L, t, "HasExitAt");
    GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca980
int32 IMapAreaPortal::lGetExitCount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? instance->GetExitCount() : 0));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca8d0
int32 IMapAreaPortal::lGetEntrancePlotIndex(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? instance->GetEntrancePlotIndex() : -1));
    return 1;
}

// Linux XP2 RVA 0x2cca9c0
int32 IMapAreaPortal::lGetExitPlotIndex(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? instance->GetExitPlotIndex(lua_tointeger(L, 2)) : -1));
    return 1;
}

// Linux XP2 RVA 0x2cca910
int32 IMapAreaPortal::lHasEntranceAt(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        int intValue;
        result = GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 2, 0, nullptr) && instance->GetEntrancePlotIndex() == intValue;
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ccaa20
int32 IMapAreaPortal::lHasExitAt(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        int intValue;
        result = GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 2, 0, nullptr) && instance->HasExitAt(intValue);
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Lua
