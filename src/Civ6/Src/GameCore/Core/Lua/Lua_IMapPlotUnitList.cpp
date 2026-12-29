#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlotUnitList.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Lua/IMapPlotUnitList.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca200
void IMapPlotUnitList::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lUnits, 0, "lUnits", 0);
    lua_setfield(L, t, "Units");
    hks_pushnamedcclosure(L, lUnitsAux, 0, "lUnitsAux", 0);
    lua_setfield(L, t, "UnitsAux");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca290
int32 IMapPlotUnitList::lUnits(lua_State * L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, GameCore::Lua::IMapPlotUnitList::lUnitsAux, 1, "lUnitsAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cca450
int32 IMapPlotUnitList::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->size());
    return 1;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"

namespace GameCore::Lua {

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
            unit = Context::Globals::GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID());
    } while (!unit && static_cast<uint>(index) < units->size());
    lua_pushinteger(L, index);
    lua_rawseti(L, state, 1);
    if (!unit) return 0;
    IUnit::Push(L, unit);
    return 1;
}

} // namespace GameCore::Lua
#endif
