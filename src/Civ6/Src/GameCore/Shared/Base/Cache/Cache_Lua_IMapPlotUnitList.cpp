#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapPlotUnitList.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapPlotUnitList.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2799f50
void IMapPlotUnitList::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IMapPlotUnitList.cpp"),
            31, 51, 0) IMapPlotUnitList());
    }
}

// Linux XP2 RVA 0x2799fd0
void IMapPlotUnitList::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lUnits, 0, "lUnits", 0);
    lua_setfield(L, t, "Units");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
}

// Linux XP2 RVA 0x279a040
int32 IMapPlotUnitList::lUnits(lua_State * L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, GameCore::Cache::Lua::IMapPlotUnitList::lUnitsAux, 1, "lUnitsAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x279a090
int32 IMapPlotUnitList::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->size());
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

namespace GameCore::Cache::Lua {

int32 IMapPlotUnitList::lUnitsAux(lua_State* L) {
    auto* units = GetInstance(L, 1, true);
    lua_pushvalue(L, -10003);
    const int state = lua_gettop(L);
    lua_rawgeti(L, state, 1);
    int index = lua_isnil(L, -1) ? -1 : lua_tointeger(L, -1);
    lua_pop(L, 1);
    if (index == -1 && units->size()) index = 0;
    if (static_cast<uint>(index) >= units->size()) return 0;
    Unit::Instance* unit = nullptr;
    do {
        const auto& id = units->at(index++);
        if (id.IsValid())
            unit = Context::GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID());
    } while (!unit && static_cast<uint>(index) < units->size());
    lua_pushinteger(L, index);
    lua_rawseti(L, state, 1);
    if (!unit) return 0;
    IUnit::Push(L, unit);
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2799fc0
void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
