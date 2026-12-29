#include "GameCore/Cache/Lua/IMapPlotUnitList.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IMapPlotUnitList.cpp.h"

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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279a040
int32 IMapPlotUnitList::lUnits(lua_State * L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, GameCore::Cache::Lua::IMapPlotUnitList::lUnitsAux, 1, "lUnitsAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279a090
int32 IMapPlotUnitList::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->size());
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "Types/Vector.inl"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"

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
